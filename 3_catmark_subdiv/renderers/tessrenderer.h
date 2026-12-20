#ifndef TESSRENDERER_H
#define TESSRENDERER_H

#include <QOpenGLShaderProgram>

#include "../mesh/mesh.h"
#include "renderer.h"

/**
 * @brief The TessellationRenderer class is responsible for rendering
 * Tessellated patches.
 */
class TessellationRenderer : public Renderer {
 public:
  TessellationRenderer();
  ~TessellationRenderer() override;

  void updateUniforms();
  void updateBuffers(Mesh& m);
  void draw();

 protected:
  QOpenGLShaderProgram* constructtessellationShader(const QString& name, const QString& tessName) const;
  void initShaders() override;
  void initBuffers() override;

  bool gatherRegularPatch(const Face& face, QVector3D out[16]);

 private:
  GLuint vao;
  GLuint cubicVao;
  GLuint meshCoordsBO, meshNormalsBO, meshIndexBO;
  GLuint cubicBO;
  int meshIBOSize;
  int patchCount;

  QOpenGLShaderProgram* tessellationShader;
  QOpenGLShaderProgram* tessellationShaderCubic;
  QOpenGLShaderProgram* currentShader;

  // Uniforms
  GLint uniModelViewMatrix, uniProjectionMatrix, uniNormalMatrix;
};

#endif  // TessRenderer_H
