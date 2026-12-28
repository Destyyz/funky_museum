#version 330 core

in vec3 vFragPosition;

out vec3 fFragTexture;

void main() {
    vec3 xTangent = dFdx( vFragPosition );
    vec3 yTangent = dFdy( vFragPosition );
    fFragTexture = normalize( cross( xTangent, yTangent ) );
}