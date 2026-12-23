#version 410
layout(vertices = 16) out;

layout(location = 0) in vec3[] vertcoords_vs;
layout(location = 0) out vec3[] vertcoords_tc;

uniform int patchType;   // 0 = B-spline, 1 = Bezier

const float M[16] = float[16](1.0, 4.0, 1.0, 0.0,    // implements weights for vertices, edges, faces
                              0.0, 4.0, 2.0, 0.0,
                              0.0, 2.0, 4.0, 0.0,
                              0.0, 1.0, 4.0, 1.0);   // B-spline to Bezier, rows scaled by 1/6

void main() {
  if (patchType == 0) {
    vertcoords_tc[gl_InvocationID] = vertcoords_vs[gl_InvocationID];
  } else {
    int i = gl_InvocationID % 4, j = gl_InvocationID / 4;
    vec3 p = vec3(0.0);
    for (int b = 0; b < 4; ++b)
      for (int a = 0; a < 4; ++a)
        p += M[i * 4 + a] * M[j * 4 + b] * vertcoords_vs[4 * b + a];
    vertcoords_tc[gl_InvocationID] = p / 36.0;  // normalize
  }

  if (gl_InvocationID == 0) {
    float tessLevel = 4.0;
    gl_TessLevelOuter[0] = tessLevel;
    gl_TessLevelOuter[1] = tessLevel;
    gl_TessLevelOuter[2] = tessLevel;
    gl_TessLevelOuter[3] = tessLevel;

    gl_TessLevelInner[0] = tessLevel;
    gl_TessLevelInner[1] = tessLevel;
  }
}