#version 330 core

in vec3 vFragPosition;
in vec3 vFragNormals;
in vec2 vFragTexCoords;

out vec3 fFragResult;

uniform sampler2D uFloorTexture;
uniform sampler2D uWallTexture;

void main() {
    fFragResult = texture(uFloorTexture, vFragTexCoords).xyz + texture(uWallTexture, vFragTexCoords).xyz;
}