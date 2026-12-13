#version 410

layout(location = 0) in vec3 pos;

uniform mat4 modelviewmatrix;
uniform mat4 projectionmatrix;

void main() {
    gl_Position = projectionmatrix * modelviewmatrix * vec4(pos, 1.0);
    gl_PointSize = 12.0;
}