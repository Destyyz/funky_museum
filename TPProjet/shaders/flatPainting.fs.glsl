#version 330 core

in vec3 vFragPosition;
in vec3 vFragNormals;
in vec2 vFragTexCoords;

out vec4 FragColor;

uniform vec3  uBaseColor;
uniform float uAlpha;

void main() {
    FragColor = vec4(uBaseColor, uAlpha);
}