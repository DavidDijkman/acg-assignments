#version 410
layout(isolines, equal_spacing) in;
out vec4 line_color;

void main() {
  float t = gl_TessCoord.x;
  vec4 p0 = gl_in[0].gl_Position;
  vec4 p1 = gl_in[1].gl_Position;
  vec4 p2 = gl_in[2].gl_Position;
  vec4 p3 = gl_in[3].gl_Position;

  float b0 = (1.0 - t) * (1.0 - t) * (1.0 - t) / 6.0;    // basis functions
  float b1 = (3.0 * t * t * t - 6.0 * t * t + 4.0) / 6.0;
  float b2 = (-3.0 * t * t * t + 3.0 * t * t + 3.0 * t + 1.0) / 6.0;
  float b3 = t * t * t / 6.0;

  gl_Position = b0*p0 + b1*p1 + b2*p2 + b3*p3;
  line_color = vec4(0.8, 0.8, 0.8, 1.0);
}