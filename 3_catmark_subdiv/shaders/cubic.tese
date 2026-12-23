#version 410
layout(quads, equal_spacing, ccw) in;

layout(location = 0) in vec3[] vertcoords_tc;
layout(location = 0) out vec3 vertcoords_te;
layout(location = 1) out vec3 vertnormals_te;

uniform mat4 modelviewmatrix;
uniform mat4 projectionmatrix;
uniform mat3 normalmatrix;
uniform int patchType;

void basis(float t, out vec4 b, out vec4 db) {
  float s = 1.0 - t;
  if (patchType == 0) {          // uniform cubic B-spline
    b  = vec4(s*s*s,             // basis
              3.0*t*t*t - 6.0*t*t + 4.0,
              -3.0*t*t*t + 3.0*t*t + 3.0*t + 1.0,
              t*t*t) / 6.0;
    db = vec4(-s*s,              // derivative
              3.0*t*t - 4.0*t,
              -3.0*t*t + 2.0*t + 1.0,
              t*t) / 2.0;
  } else {                       // Bernstein
    b  = vec4(s*s*s, 3.0*t*s*s, 3.0*t*t*s, t*t*t);  // basis
                                                    // derivative
    db = vec4(-3.0*s*s, 3.0*s*(1.0 - 3.0*t), 3.0*t*(2.0 - 3.0*t), 3.0*t*t);
  }
}

void main() {
  vec4 bu, dbu, bv, dbv;
  basis(gl_TessCoord.x, bu, dbu);
  basis(gl_TessCoord.y, bv, dbv);

  vec3 pos = vec3(0.0), dPu = vec3(0.0), dPv = vec3(0.0);
  for (int j = 0; j < 4; ++j) { // tensor product
    for (int i = 0; i < 4; ++i) {
      vec3 p = vertcoords_tc[4 * j + i];
      pos += bu[i] * bv[j] * p;
      dPu += dbu[i] * bv[j] * p;
      dPv += bu[i] * dbv[j] * p;
    }
  }

  vec3 n = normalize(cross(dPu, dPv)); // analytical normal
  gl_Position = projectionmatrix * modelviewmatrix * vec4(pos, 1.0);
  vertcoords_te = vec3(modelviewmatrix * vec4(pos, 1.0));
  vertnormals_te = normalize(normalmatrix * n);
}