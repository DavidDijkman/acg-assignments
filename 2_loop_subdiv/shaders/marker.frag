#version 410

uniform vec4 colour;
uniform bool roundPoint;   // true when drawing GL_POINTS

out vec4 fColor;

void main() {
  if (roundPoint) {
    vec2 c = gl_PointCoord - vec2(0.5); //gl_PointCoord is only defined on vertex select
    if (dot(c, c) > 0.25) discard;
  }
  fColor = colour;
}