#include "curverenderer.h"

/**
 * @brief CurveRenderer::~CurveNetRenderer Destructor of the subdivision curve
 * renderer.
 */
CurveRenderer::~CurveRenderer() {
  gl->glDeleteVertexArrays(1, &vao);
  gl->glDeleteBuffers(1, &vbo);
}

/**
 * @brief CurveRenderer::initShaders Initialises the different shaders used
 * in the subdivision curve renderer.
 */
void CurveRenderer::initShaders() {
  shaders.insert(ShaderType::FLAT, constructDefaultShader("flat"));

  QString pathVert = ":/shaders/flat.vert";
  QString pathGeom = ":/shaders/curvature.geom";
  QString pathFrag = ":/shaders/flat.frag";

  QOpenGLShaderProgram* g = new QOpenGLShaderProgram();
  g->addShaderFromSourceFile(QOpenGLShader::Vertex, pathVert);
  g->addShaderFromSourceFile(QOpenGLShader::Geometry, pathGeom);
  g->addShaderFromSourceFile(QOpenGLShader::Fragment, pathFrag);
  g->link();

  shaders.insert(ShaderType::CURVATURE, g);

  shaders.insert(ShaderType::QUADRATIC, constructTessellationShader("quadratics"));
  shaders.insert(ShaderType::CUBIC, constructTessellationShader("cubics"));

}

/**
 * @brief CurveRenderer::initBuffers Initialises the buffers.
 */
void CurveRenderer::initBuffers() {
  // TODO: ✓✓
  // create vao
  gl->glGenVertexArrays(1, &vao);
  // bind vao
  gl->glBindVertexArray(vao);
  // generate single buffer object
  gl->glGenBuffers(1, &vbo);
  // bind it
  gl->glBindBuffer(GL_ARRAY_BUFFER, vbo);
  // enable vertex attribute array with index 0 in the currently bound vao
  gl->glEnableVertexAttribArray(0);
  // tell the currently bound vao what the layout is of the vbo
  gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
  // unbind
  gl->glBindVertexArray(0);
}

/**
 * @brief CurveRenderer::updateBuffers Updates the contents of the buffers.
 * @param sc The subdivision curve containing the information to update the
 * buffer(s) with.
 */
void CurveRenderer::updateBuffers(SubdivisionCurve& curve) {
  const QVector<QVector2D>& P = curve.getNetCoords();   // adjust to your API
  curveCount = P.size();
  QVector<QVector2D> data;

  if (settings->useGPU) {
    // sliding window of `degree + 1` points per patch
    const int w = settings->degree + 1;
    const int patches = curveCount - w + 1; // full windows only

    for (int i = 0; i < patches; ++i)
      for (int k = 0; k < w; ++k)
        data.append(P[i + k]);        // construct patches by sliding window

    vboSize = data.size();

  } else {
    data = curve.subdivide(P, settings->level);
    vboSize = data.size();
  }

  gl->glBindBuffer(GL_ARRAY_BUFFER, vbo);
  gl->glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(QVector2D),
               data.constData(), GL_DYNAMIC_DRAW);
  gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

/**
 * @brief CurveRenderer::draw Draws the subdivision curve on the screen.
 * Uses the contents of the vertex array buffer for drawing. The size of the
 * draw array is expected to be stored in vboSize.
 */
void CurveRenderer::draw() {
  gl->glBindVertexArray(vao);

  if (settings->useGPU) {
    QOpenGLShaderProgram* s =
        shaders[settings->degree == 2 ? ShaderType::QUADRATIC
                                      : ShaderType::CUBIC];
    s->bind();
    s->setUniformValue("tessLevel", float(settings->level));
    gl->glPatchParameteri(GL_PATCH_VERTICES, settings->degree + 1);
    gl->glDrawArrays(GL_PATCHES, 0, vboSize);
  } else {
    drawCPU();
  }

  gl->glBindVertexArray(0);
}

/**
 * @brief CurveRenderer::draw Draws the subdivision curve on the CPU,
 * adds curvature if necessary, and highlights the section of the curve affected
 * by the selected control point.
 */
void CurveRenderer::drawCPU() {

  if (settings->showCurvature) {
    shaders[ShaderType::CURVATURE]->bind();
    gl->glDrawArrays(GL_LINE_STRIP_ADJACENCY, 0, vboSize);
  }

  shaders[ShaderType::FLAT]->bind();
  gl->glDrawArrays(GL_LINE_STRIP, 0, vboSize);  // S[0]..S[n-1], S[0]

  // Draw highlight for control point influence
  const int highlightFirst = qMax(0, infRange.first - 1); // add extra on both ends, since the connecting lines still change
  const int highlightLast = qMin(vboSize - 1, infRange.second + 1);
  int highlightCount = highlightLast - highlightFirst + 1;

  if (!settings->useGPU && settings->selectedPoint > -1) {
    if (infRange.second >= infRange.first) {
      QOpenGLShaderProgram* s = shaders[ShaderType::FLAT];
      s->bind();
      s->setUniformValue("lineColor", QVector4D(1.0f, 0.3f, 0.2f, 1.0f)); // colour red
      gl->glDrawArrays(GL_LINE_STRIP, highlightFirst, highlightCount);
      s->setUniformValue("lineColor", QVector4D(0.8f, 0.8f, 0.8f, 1.0f));
    }
  }
}
