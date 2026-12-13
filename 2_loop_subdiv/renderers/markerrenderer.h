#ifndef MARKERRENDERER_H
#define MARKERRENDERER_H

#include <QOpenGLShaderProgram>

#include "renderer.h"

/**
 * @brief Draws the selection highlights: a dot on a vertex and a line on an edge.
 */
class MarkerRenderer : public Renderer {
 public:
  MarkerRenderer();
  ~MarkerRenderer() override;

  void setVertex(const QVector3D& p);
  void setEdge(const QVector3D& a, const QVector3D& b);
  void clearVertex() { hasVertex = false; }
  void clearEdge() { hasEdge = false; }
  void draw();

 protected:
  void initShaders() override;
  void initBuffers() override;

 private:
  void upload();

  GLuint vao = 0;
  GLuint vbo = 0;
  QVector3D coords[3];          // [0] vertex, [1] and [2] edge end points
  bool hasVertex = false;
  bool hasEdge = false;
  bool dirty = true;            // signifies if any of the selection has changed
};

#endif  // MARKERRENDERER_H