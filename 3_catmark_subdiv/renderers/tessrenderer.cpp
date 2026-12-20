#include "tessrenderer.h"

/**
 * @brief TessellationRenderer::TessellationRenderer Creates a new tessellation
 * renderer.
 */
TessellationRenderer::TessellationRenderer() : meshIBOSize(0) {}

/**
 * @brief TessellationRenderer::~TessellationRenderer Deconstructor.
 */
TessellationRenderer::~TessellationRenderer() {
  if (!gl) return;
  gl->glDeleteVertexArrays(1, &vao);
  gl->glDeleteVertexArrays(1, &cubicVao);
  gl->glDeleteBuffers(1, &meshCoordsBO);
  gl->glDeleteBuffers(1, &meshNormalsBO);
  gl->glDeleteBuffers(1, &meshIndexBO);
  gl->glDeleteBuffers(1, &cubicBO);
}

/**
 * @brief TessellationRenderer::initShaders Initializes the shaders used for the
 * Tessellation.
 */
void TessellationRenderer::initShaders() {
  tessellationShader = constructtessellationShader("patch", "patch");
  tessellationShaderCubic = constructtessellationShader("patch", "cubic");
  currentShader = tessellationShader;
}

/**
 * @brief TessellationRenderer::constructtessellationShader Constructs a shader
 * consisting of a vertex shader, tessellation control shader, tessellation
 * evaluation shader and a fragment shader. The shaders are assumed to follow
 * the naming convention: <name>.vert, <name.tesc>, <name.tese> and <name>.frag.
 * All of these files have to exist for this function to work successfully.
 * @param name Name of the shader.
 * @return The constructed shader.
 */
QOpenGLShaderProgram* TessellationRenderer::constructtessellationShader(
    const QString& name, const QString& tessName) const {
  QString pathVert = ":/shaders/" + name + ".vert";
  QString pathTesC = ":/shaders/" + tessName + ".tesc";
  QString pathTesE = ":/shaders/" + tessName + ".tese";
  QString pathFrag = ":/shaders/" + name + ".frag";
  QString pathShading = ":/shaders/shading.glsl";

  // we use the qt wrapper functions for shader objects
  QOpenGLShaderProgram* shader = new QOpenGLShaderProgram();
  shader->addShaderFromSourceFile(QOpenGLShader::Vertex, pathVert);
  shader->addShaderFromSourceFile(QOpenGLShader::TessellationControl, pathTesC);
  shader->addShaderFromSourceFile(QOpenGLShader::TessellationEvaluation,
                                  pathTesE);
  shader->addShaderFromSourceFile(QOpenGLShader::Fragment, pathFrag);
  shader->addShaderFromSourceFile(QOpenGLShader::Fragment, pathShading);
  shader->link();
  return shader;
}

/**
 * @brief TessellationRenderer::initBuffers Initializes the buffers. Uses
 * indexed rendering. The coordinates and normals are passed into the shaders.
 */
void TessellationRenderer::initBuffers() {
  gl->glGenVertexArrays(1, &vao);
  gl->glBindVertexArray(vao);

  gl->glGenBuffers(1, &meshCoordsBO);
  gl->glBindBuffer(GL_ARRAY_BUFFER, meshCoordsBO);
  gl->glEnableVertexAttribArray(0);
  gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

  gl->glGenBuffers(1, &meshNormalsBO);
  gl->glBindBuffer(GL_ARRAY_BUFFER, meshNormalsBO);
  gl->glEnableVertexAttribArray(1);
  gl->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

  gl->glGenBuffers(1, &meshIndexBO);
  gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshIndexBO);

  gl->glBindVertexArray(0);

  gl->glGenVertexArrays(1, &cubicVao);
  gl->glBindVertexArray(cubicVao);

  gl->glGenBuffers(1, &cubicBO);
  gl->glBindBuffer(GL_ARRAY_BUFFER, cubicBO);
  gl->glEnableVertexAttribArray(0);
  gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);

  gl->glBindVertexArray(0);
}

/**
 * @brief TessellationRenderer::updateBuffers Updates the buffers based on the
 * provided mesh.
 * @param mesh The mesh to update the buffer contents with.
 */
void TessellationRenderer::updateBuffers(Mesh& currentMesh) {
  QVector<QVector3D>& vertexCoords = currentMesh.getVertexCoords();
  QVector<QVector3D>& vertexNormals = currentMesh.getVertexNorms();
  QVector<unsigned int>& meshIndices = currentMesh.getQuadIndices();

  gl->glBindBuffer(GL_ARRAY_BUFFER, meshCoordsBO);
  gl->glBufferData(GL_ARRAY_BUFFER, sizeof(QVector3D) * vertexCoords.size(),
                   vertexCoords.data(), GL_DYNAMIC_DRAW);

  gl->glBindBuffer(GL_ARRAY_BUFFER, meshNormalsBO);
  gl->glBufferData(GL_ARRAY_BUFFER, sizeof(QVector3D) * vertexNormals.size(),
                   vertexNormals.data(), GL_DYNAMIC_DRAW);

  gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshIndexBO);
  gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                   sizeof(unsigned int) * meshIndices.size(),
                   meshIndices.data(), GL_DYNAMIC_DRAW);

  meshIBOSize = meshIndices.size();

  QVector<QVector3D> patchCoords;
  for (const Face& face : currentMesh.getFaces()) {
    QVector3D p[16];
    if (gatherRegularPatch(face, p)) for (int k = 0; k < 16; ++k) patchCoords.append(p[k]);
  }

  patchCount = patchCoords.size() / 16;

  gl->glBindBuffer(GL_ARRAY_BUFFER, cubicBO);
  gl->glBufferData(GL_ARRAY_BUFFER, sizeof(QVector3D) * patchCoords.size(),
                 patchCoords.constData(), GL_DYNAMIC_DRAW);
}

/**
 * @brief TessellationRenderer::updateUniforms Updates the uniforms in the
 * shader.
 */
void TessellationRenderer::updateUniforms() {
  uniModelViewMatrix = currentShader->uniformLocation("modelviewmatrix");
  uniProjectionMatrix = currentShader->uniformLocation("projectionmatrix");
  uniNormalMatrix = currentShader->uniformLocation("normalmatrix");

  gl->glUniformMatrix4fv(uniModelViewMatrix, 1, false,
                         settings->modelViewMatrix.data());
  gl->glUniformMatrix4fv(uniProjectionMatrix, 1, false,
                         settings->projectionMatrix.data());
  gl->glUniformMatrix3fv(uniNormalMatrix, 1, false,
                         settings->normalMatrix.data());

  if (settings->patchType != PatchType::Planar)
      currentShader->setUniformValue(
          "patchType", settings->patchType == PatchType::Bezier ? 1 : 0);
}

/**
 * @brief MeshRenderer::draw Draw call.
 */
void TessellationRenderer::draw() {
  const bool planar = settings->patchType == PatchType::Planar;
  currentShader = planar ? tessellationShader : tessellationShaderCubic;
  currentShader->bind();

  updateUniforms();

  if (planar) {
    gl->glBindVertexArray(vao);
    gl->glPatchParameteri(GL_PATCH_VERTICES, 4);
    gl->glDrawElements(GL_PATCHES, meshIBOSize, GL_UNSIGNED_INT, nullptr);
  } else if (patchCount > 0) {
    gl->glBindVertexArray(cubicVao);
    gl->glPatchParameteri(GL_PATCH_VERTICES, 16);
    gl->glDrawArrays(GL_PATCHES, 0, 16 * patchCount);
  }

  gl->glBindVertexArray(0);
  currentShader->release();
}

/**
 * @brief TessellationRenderer::gatherRegularPatch collects vertices for a patch containing
 * all 16 necessary vertices for a cubic patch.
 * @param face is the face to be collected for
 * @param out is where the output coords are going
 * @returns true unless f is not a centre quad of a regular 3x3 patch.
 */
bool TessellationRenderer::gatherRegularPatch(const Face& face, QVector3D out[16]) {
  if (face.valence != 4) return false;

  const HalfEdge* h = face.side;
  const int cIdx[4] = {5, 6, 10, 9};     // p11, p21, p22, p12
  const int xIdx[4] = {1, 7, 14, 8};     // outer vertex at h->origin
  const int yIdx[4] = {2, 11, 13, 4};    // outer vertex at the head of h
  const int kIdx[4] = {0, 3, 15, 12};    // diagonal corner at h->origin

  for (int k = 0; k < 4; ++k, h = h->next) {
    const Vertex* q = h->origin;
    if (q->valence != 4 || q->isBoundaryVertex()) return false;

    const HalfEdge* t = h->twin;                          // edge neighbour
    if (!t || t->face->valence != 4) return false;

    const HalfEdge* g = t->next;                          // leaves q outwards
    const HalfEdge* gt = g->twin;                         // diagonal neighbour
    if (!gt || gt->face->valence != 4) return false;

    out[cIdx[k]] = q->coords;
    out[xIdx[k]] = g->next->origin->coords;
    out[yIdx[k]] = t->prev->origin->coords;
    out[kIdx[k]] = gt->prev->origin->coords;
  }
  return true;
}
