#include "mainview.h"

#include <math.h>

#include <QLoggingCategory>
#include <QOpenGLVersionFunctionsFactory>
#include <QApplication>

/**
 * @brief MainView::MainView
 * @param Parent
 */
MainView::MainView(QWidget* Parent) : QOpenGLWidget(Parent), scale(1.0f), virtualPos(0.0, 0.0), lastPos(0.0, 0.0) {}

/**
 * @brief MainView::~MainView Deconstructs the main view.
 */
MainView::~MainView() {
  debugLogger.stopLogging();
  makeCurrent();
}

/**
 * @brief MainView::initializeGL Initializes the opengl functions and settings,
 * initialises the renderers and sets up the debugger.
 */
void MainView::initializeGL() {
  initializeOpenGLFunctions();
  qDebug() << ":: OpenGL initialized";

  connect(&debugLogger, SIGNAL(messageLogged(QOpenGLDebugMessage)), this,
          SLOT(onMessageLogged(QOpenGLDebugMessage)), Qt::DirectConnection);

  if (debugLogger.initialize()) {
    QLoggingCategory::setFilterRules(
        "qt.*=false\n"
        "qt.text.font.*=false");
    qDebug() << ":: Logging initialized";
    debugLogger.startLogging(QOpenGLDebugLogger::SynchronousLogging);
    debugLogger.enableMessages();
  }

  QString glVersion;
  glVersion = reinterpret_cast<const char*>(glGetString(GL_VERSION));
  qDebug() << ":: Using OpenGL" << qPrintable(glVersion);

  makeCurrent();
  // Enable depth buffer
  glEnable(GL_DEPTH_TEST);
  // Default is GL_LESS
  glDepthFunc(GL_LEQUAL);

  // grab the opengl context
  QOpenGLFunctions_4_1_Core* functions =
      QOpenGLVersionFunctionsFactory::get<QOpenGLFunctions_4_1_Core>(
          this->context());

  // initialize renderers here with the current context
  meshRenderer.init(functions, &settings);
  markerRenderer.init(functions, &settings);
}

/**
 * @brief MainView::resizeGL Handles window resizing.
 * @param newWidth The new width of the window in pixels.
 * @param newHeight The new height of the window in pixels.
 */
void MainView::resizeGL(int newWidth, int newHeight) {
  qDebug() << ".. resizeGL";

  settings.dispRatio = float(newWidth) / float(newHeight);

  settings.projectionMatrix.setToIdentity();
  settings.projectionMatrix.perspective(settings.FoV, settings.dispRatio, 0.1f,
                                        40.0f);
  updateMatrices();
}

/**
 * @brief MainView::updateMatrices Updates the matrices used for the model
 * transforms.
 */
void MainView::updateMatrices() {
  settings.modelViewMatrix.setToIdentity();
  settings.modelViewMatrix.translate(QVector3D(0.0, 0.0, -3.0));
  settings.modelViewMatrix.scale(scale);
  settings.modelViewMatrix.rotate(rotationQuaternion);

  settings.normalMatrix = settings.modelViewMatrix.normalMatrix();

  settings.uniformUpdateRequired = true;

  update();
}

/**
 * @brief MainView::updateBuffers Updates the buffers of the renderers.
 * @param mesh The mesh used to update the buffer content with.
 */
void MainView::updateBuffers(Mesh& mesh) {
  mesh.extractAttributes();

  pickCoords.clear();
  for (const Vertex& v : mesh.getVertices()) pickCoords.append(v.coords);

  // One entry per undirected edge. Same rule as geometryRefinement:
  // boundary edges have twinIdx() == -1, so they always pass.
  pickEdges.clear();
  const QVector<HalfEdge>& hes = mesh.getHalfEdges();
  for (int h = 0; h < hes.size(); ++h) {
    if (h > hes[h].twinIdx()) {
      pickEdges.append({hes[h].origin->index, hes[h].next->origin->index});
    }
  }

  settings.selectedVertex = -1;
  settings.selectedEdge = -1;
  markerRenderer.clearVertex();
  markerRenderer.clearEdge();

  meshRenderer.updateBuffers(mesh);
  update();
}


/**
 * @brief MainView::paintGL Draw call.
 */
void MainView::paintGL() {
  glClearColor(0.0, 0.0, 0.0, 1.0);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (settings.wireframeMode) {
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  } else {
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  }

  if (settings.modelLoaded) {
    meshRenderer.draw();
    markerRenderer.draw();
  }
}

/**
 * @brief MainView::toNormalizedScreenCoordinates Normalizes the mouse
 * coordinates to screen coordinates.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @return A vector containing the normalized x and y screen coordinates.
 */
QVector2D MainView::toNormalizedScreenCoordinates(float x, float y) {
  float xRatio = x / float(width());
  float yRatio = y / float(height());

  // By default, the drawing canvas is the square [-1,1]^2:
  float xScene = (1 - xRatio) * -1 + xRatio * 1;
  // Note that the origin of the canvas is in the top left corner (not the lower
  // left).
  float yScene = yRatio * -1 + (1 - yRatio) * 1;

  return {xScene, yScene};
}

/**
 * @brief MainView::mouseMoveEvent Handles the dragging and rotating of the mesh
 * by looking at the mouse movement.
 * @param event Mouse event.
 */
void MainView::mouseMoveEvent(QMouseEvent* event) {
  if (event->buttons() == Qt::LeftButton && dragging) {
    QVector2D sPos = toNormalizedScreenCoordinates(event->position().x(),
                                                   event->position().y());
    QVector3D newVec = QVector3D(sPos.x(), sPos.y(), 0.0);

    // project onto sphere
    float sqrZ = 1.0f - QVector3D::dotProduct(newVec, newVec);
    if (sqrZ > 0) {
      newVec.setZ(sqrt(sqrZ));
    } else {
      newVec.normalize();
    }

    QVector3D v2 = newVec.normalized();
    // reset if we are starting a drag
    if (!dragging) {
      dragging = true;
      oldVec = newVec;
      return;
    }

    // calculate axis and angle
    QVector3D v1 = oldVec.normalized();
    QVector3D N = QVector3D::crossProduct(v1, v2).normalized();
    if (N.length() == 0.0f) {
      oldVec = newVec;
      return;
    }
    float dot = QVector3D::dotProduct(v1, v2);
    dot = std::max(-1.0f, std::min(1.0f, dot)); // clamp
    float angle = 180.0f / M_PI * acos(dot);

    rotationQuaternion =
        QQuaternion::fromAxisAndAngle(N, angle) * rotationQuaternion;
    updateMatrices();

    // for next iteration
    oldVec = newVec;
  } else {
    // to reset drag
    oldVec = QVector3D();
  }
}

void MainView::rotateArcballFromVirtualPos()
{
    QVector2D sPos = virtualPos;   // already normalized-ish

    QVector3D newVec(sPos.x(), sPos.y(), 0.0);

    // project onto unit sphere
    float sqrZ = 1.0f - QVector3D::dotProduct(newVec, newVec);
    if (sqrZ > 0) {
        newVec.setZ(std::sqrt(sqrZ));
    } else {
        newVec.normalize();
    }

    QVector3D v2 = newVec.normalized();

    if (!hasOldVec) {
        oldVec = newVec;
        hasOldVec = true;
        return;
    }

    QVector3D v1 = oldVec.normalized();
    QVector3D N = QVector3D::crossProduct(v1, v2);

    if (N.lengthSquared() < 1e-6f)
        return;

    N.normalize();
    float dot = QVector3D::dotProduct(v1, v2);
    dot = qBound(-1.0f, dot, 1.0f);
    float angle = qRadiansToDegrees(std::acos(dot));

    rotationQuaternion = QQuaternion::fromAxisAndAngle(N, angle) * rotationQuaternion;
    updateMatrices();

    oldVec = newVec;
}


/**
 * @brief MainView::mouseSelect finds the vertex or edge that best fits the clicked position
 * by projecting all vertices and edges onto a plane.
 * @param clickPos Mouse event.
 */
void MainView::meshSelect(QPointF clickPos) {
  const QMatrix4x4 mvp = settings.projectionMatrix * settings.modelViewMatrix;
  const float w = float(width());
  const float h = float(height());

  // project every vertex to widget pixels once.
  QVector<QPointF> screen(pickCoords.size());
  QVector<bool> visible(pickCoords.size(), false); // initialized to false, vertices outside visible screen are not added.

  for (int i = 0; i < pickCoords.size(); ++i) {
    const QVector4D clip = mvp * QVector4D(pickCoords[i], 1.0f);
    if (clip.w() <= 0.0f) continue;                    // behind the camera
    const QVector3D ndc = clip.toVector3DAffine();
    if (ndc.z() < -1.0f || ndc.z() > 1.0f) continue;   // outside near/far
    screen[i] = QPointF((ndc.x() * 0.5f + 0.5f) * w,
                        (1.0f - (ndc.y() * 0.5f + 0.5f)) * h);
    visible[i] = true;
  }

  const float maxDist2 = clickDist * clickDist;
  float bestDist2 = maxDist2;

  if (settings.selectionMode == SelectionMode::Vertex) {  // for vertices we pick the vertex closest to the clicking point
    int best = -1;  
    for (int i = 0; i < screen.size(); ++i) {
      if (!visible[i]) continue;
      const QPointF d = screen[i] - clickPos;
      const float dist2 = float(d.x() * d.x() + d.y() * d.y());
      if (dist2 <= bestDist2) { bestDist2 = dist2; best = i; }
    }

    settings.selectedVertex = best;
    settings.selectedEdge = -1;
    markerRenderer.clearEdge();
    if (best >= 0) markerRenderer.setVertex(pickCoords[best]);
    else           markerRenderer.clearVertex();

  } else {  // for edges we choose the edge we clicked closest to (perpendicular distance)
    int best = -1;
    for (int e = 0; e < pickEdges.size(); ++e) {
      const int a = pickEdges[e].first, b = pickEdges[e].second;
      if (!visible[a] || !visible[b]) continue;

      const QPointF ab = screen[b] - screen[a];
      const double len2 = QPointF::dotProduct(ab, ab);
      double t = 0.0;
      if (len2 > 1e-9)
        t = qBound(0.0, QPointF::dotProduct(clickPos - screen[a], ab) / len2, 1.0);
      const QPointF d = clickPos - (screen[a] + t * ab);   // to the closest point on the segment
      const float dist2 = float(d.x() * d.x() + d.y() * d.y());
      if (dist2 <= bestDist2) { bestDist2 = dist2; best = e; }
    }

    settings.selectedEdge = best;
    settings.selectedVertex = -1;
    markerRenderer.clearVertex();
    if (best >= 0)
      markerRenderer.setEdge(pickCoords[pickEdges[best].first],
                             pickCoords[pickEdges[best].second]);
    else
      markerRenderer.clearEdge();
  }

  update();
}

/**
 * @brief MainView::mousePressEvent Handles presses by the mouse. Currently does
 * nothing except setting focus.
 * @param event Mouse event.
 */
void MainView::mousePressEvent(QMouseEvent* event) {
    setFocus();

    if (event->buttons() == Qt::LeftButton) {

        dragging = true;
        oldVec = QVector3D();

        hasOldVec = false;
        virtualPos = QVector2D(0, 0);
        lastPos = event->globalPosition();
        setCursor(Qt::BlankCursor);

        // Start receiving ALL mouse releases globally
        qApp->installEventFilter(this);
    }
}


/**
 * @brief MainView::mousePressEvent Handles presses by the mouse. Currently does
 * nothing except setting focus.
 * @param event Mouse event.
 */
void MainView::mouseReleaseEvent(QMouseEvent* event) {
  setFocus();
  if (event->button() == Qt::LeftButton) {
    dragging = false;
    const QPointF diff = event->globalPosition() - lastPos;
    if (diff.x() * diff.x() + diff.y() * diff.y() < clickDist * clickDist) {
      meshSelect(event->position());   // widget-local pixels
    }
    unsetCursor();
    releaseMouse();
  }
}

void MainView::focusOutEvent(QFocusEvent* event) {
    if (dragging) {
        releaseMouse();
        unsetCursor();
        dragging = false;
    }
    QWidget::focusOutEvent(event);
}

bool MainView::eventFilter(QObject *obj, QEvent *event)
{
    if (dragging &&
        (event->type() == QEvent::MouseButtonRelease ||
         event->type() == QEvent::MouseButtonDblClick))
    {
        dragging = false;

        QCursor::setPos(lastPos.toPoint());

        unsetCursor();
        qApp->removeEventFilter(this);

        return false;
    }

    return QWidget::eventFilter(obj, event);
}

/**
 * @brief MainView::wheelEvent Handles zooming of the view.
 * @param event Mouse event.
 */
void MainView::wheelEvent(QWheelEvent* event) {
  // Delta is usually 120
  float phi = 1.0f + (event->angleDelta().y() / 2000.0f);
  scale = fmin(fmax(phi * scale, 0.01f), 100.0f);
  updateMatrices();
}

/**
 * @brief MainView::keyPressEvent Handles keyboard shortcuts. Currently support
 * 'Z' for wireframe mode and 'R' to reset orientation.
 * @param event Mouse event.
 */
void MainView::keyPressEvent(QKeyEvent* event) {
  switch (event->key()) {
    case 'Z':
      settings.wireframeMode = !settings.wireframeMode;
      update();
      break;
    case 'R':
      scale = 1.0f;
      rotationQuaternion = QQuaternion();
      updateMatrices();
      update();
      break;
  }
}

/**
 * @brief MainView::onMessageLogged Helper function for logging messages.
 * @param message The message to log.
 */
void MainView::onMessageLogged(QOpenGLDebugMessage Message) {
  qDebug() << " → Log:" << Message;
}
