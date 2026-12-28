#version 330 core

layout (location = 0) in vec3 aVertexPosition;
layout (location = 1) in vec3 aVertexNormals;
layout (location = 2) in vec2 aVertexTexCoords;

uniform mat4 uMVPMatrix;
uniform mat4 uMVMatrix;
uniform mat4 uNormalMatrix;

out vec3 vFragPosition;
out vec3 vFragNormals;
out vec2 vFragTexCoords;

void main() {

    // Position en espace caméra
    vFragPosition = (uMVMatrix * vec4(aVertexPosition, 1.0)).xyz;

    // Normale en espace caméra
    vFragNormals = normalize((uNormalMatrix * vec4(aVertexNormals, 0.0)).xyz);

    vFragTexCoords = aVertexTexCoords;

    gl_Position = uMVPMatrix * vec4(aVertexPosition, 1.0);
}