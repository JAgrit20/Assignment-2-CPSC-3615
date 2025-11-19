#version 150
in vec4 vPosition;

uniform vec4 uFaceColour;
uniform mat4 uModelView;
uniform mat4 uProjection;

out vec4 vColour;
  
void main() {
  gl_Position = uProjection * uModelView * vPosition;
  vColour = uFaceColour;
}
