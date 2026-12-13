#include "markerrenderer.h"

/**
 * @brief MarkerRenderer::MarkerRenderer Creates a new marker renderer.
 */
MarkerRenderer::MarkerRenderer() {}

/**
 * @brief MarkerRenderer::~MarkerRenderer Deconstructor.
 */
MarkerRenderer::~MarkerRenderer() {
  if (!gl) return;              // init() never ran
  gl->glDeleteVertexArrays(1, &vao);
  gl->glDeleteBuffers(1, &vbo);
}

/**
 * @brief MarkerRenderer::initShaders Initializes the shaders used to draw markers
 */
void MarkerRenderer::initShaders() {
  shaders.insert(ShaderType::MARKER, constructDefaultShader("marker"));
}

/**
 * @brief MarkerRenderer::initBuffers Initializes the buffers. Uses indexed
 * rendering. The coordinates and normals are passed into the shaders.
 */
void MarkerRenderer::initBuffers() {
  gl->glGenVertexArrays(1, &vao);
  gl->glBindVertexArray(vao);

  gl->glGenBuffers(1, &vbo);
  gl->glBindBuffer(GL_ARRAY_BUFFER, vbo);
  gl->glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(QVector3D), nullptr,
                   GL_DYNAMIC_DRAW);
  gl->glEnableVertexAttribArray(0);
  gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

  gl->glBindVertexArray(0);
}

/**
 * @brief MarkerRenderer::upload uploads the buffer data.
 */
void MarkerRenderer::upload() {
  gl->glBindBuffer(GL_ARRAY_BUFFER, vbo);
  gl->glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(QVector3D), coords);
}

/**
 * @brief MarkerRenderer::setVertex is a setter for the selected vertex.
 * 
 * @param p the new selected vertex coordinates
 */
void MarkerRenderer::setVertex(const QVector3D& p) {
  coords[0] = p;
  hasEdge = false;
  hasVertex = true;
  dirty = true;;
}

/**
 * @brief MarkerRenderer::setEdge is a setter for the selected edge.
 * 
 * @param p the new selected edge start and end coordinates
 */
void MarkerRenderer::setEdge(const QVector3D& a, const QVector3D& b) {
  coords[1] = a;
  coords[2] = b;
  hasVertex = false;
  hasEdge = true;
  dirty = true;;
}

/**
 * @brief MarkerRenderer::draw Draw call.
 */
void MarkerRenderer::draw() {
  if (!hasVertex && !hasEdge) return;

  if (dirty) {
    upload();
    dirty = false;
  }

  QOpenGLShaderProgram* s = shaders[ShaderType::MARKER];
  s->bind();

  s->setUniformValue("modelviewmatrix", settings->modelViewMatrix);
  s->setUniformValue("projectionmatrix", settings->projectionMatrix);

  gl->glBindVertexArray(vao);
  gl->glEnable(GL_PROGRAM_POINT_SIZE);
  gl->glDisable(GL_DEPTH_TEST);            // markers stay visible

  if (hasEdge) { // draw a highlighted egde
    s->setUniformValue("colour", QVector4D(1.0f, 0.8f, 0.0f, 1.0f));
    s->setUniformValue("roundPoint", false);
    gl->glDrawArrays(GL_LINES, 1, 2);
  }
  if (hasVertex) { // draw a highlighted vertex
    s->setUniformValue("colour", QVector4D(1.0f, 0.0f, 0.0f, 1.0f));
    s->setUniformValue("roundPoint", true);
    gl->glDrawArrays(GL_POINTS, 0, 1);
  }

  gl->glEnable(GL_DEPTH_TEST);
  gl->glBindVertexArray(0);
  s->release();
}