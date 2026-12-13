#ifndef MAINVIEW_H
#define MAINVIEW_H

#include <QMouseEvent>
#include <QOpenGLDebugLogger>
#include <QOpenGLFunctions_4_1_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLWidget>

#include "mesh/mesh.h"
#include "renderers/meshrenderer.h"
#include "renderers/markerrenderer.h"

/**
 * @brief The MainView class represents the main view of the UI. It handles and
 * orchestrates the different renderers.
 */
class MainView : public QOpenGLWidget, protected QOpenGLFunctions_4_1_Core {
  Q_OBJECT

 public:
  MainView(QWidget* Parent = nullptr);
  ~MainView() override;

  void updateMatrices();
  void updateUniforms();
  void updateBuffers(Mesh& mesh);

 protected:
  void initializeGL() override;
  void resizeGL(int newWidth, int newHeight) override;
  void paintGL() override;

  void mouseMoveEvent(QMouseEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void focusOutEvent(QFocusEvent* event) override;
  void wheelEvent(QWheelEvent* event) override;
  void keyPressEvent(QKeyEvent* event) override;
  bool eventFilter(QObject *obj, QEvent *event) override;

 private:
  QVector2D toNormalizedScreenCoordinates(float x, float y);

     void rotateArcballFromVirtualPos();

  QOpenGLDebugLogger debugLogger;

  void initializeMarker();
  void meshSelect(QPointF clickPos);

  // for mouse interactions:
  float scale;
  QPointF lastPos;
  QPointF windowCenter;
  QVector2D virtualPos;
  QVector3D oldVec;
  QQuaternion rotationQuaternion;
  bool dragging;
  bool hasOldVec = false;

  MeshRenderer meshRenderer;
  MarkerRenderer markerRenderer;

  Settings settings;

  // for selecting vertices/edges
  float clickDist = 10.0F;        // tolerance on distance from actual vertex/edge
  QVector<QVector3D> pickCoords;
  QVector<QPair<int, int>> pickEdges;

  // we make mainwindow a friend so it can access settings
  friend class MainWindow;
 private slots:
  void onMessageLogged(QOpenGLDebugMessage Message);
};

#endif  // MAINVIEW_H
