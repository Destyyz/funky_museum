#version 330 core

#define MAX_LIGHTS 16

struct LightUniform {
    vec3 position;
    vec3 intensity;
};

in vec3 vFragPosition;
in vec3 vFragNormals;
in vec2 vFragTexCoords;

out vec4 fFragColor;

uniform LightUniform uLightPoint[MAX_LIGHTS];
uniform LightUniform uLightDir[MAX_LIGHTS];
uniform int uNbLightPoint;
uniform int uNbLightDir;

uniform vec3 uKd;
uniform vec3 uKs;
uniform float uShininess;

uniform sampler2D uTexture;


vec3 blinnPhongDirectional(vec3 wi, vec3 li, vec3 N, vec3 V, vec3 albedo) {
    wi = normalize(wi);
    vec3 halfVector = normalize(V + wi);

    float diff = max(dot(wi, N), 0.0);
    float spec = max(dot(halfVector, N), 0.0);

    return li * (uKd * albedo * diff + uKs * pow(spec, uShininess));
}


vec3 blinnPhongPoint(vec3 lightPos, vec3 lightIntensity, vec3 N, vec3 V, vec3 albedo) {
    vec3 toLight = lightPos - vFragPosition;
    float d = length(toLight);
    vec3 wi = normalize(toLight);
    vec3 li = min(lightIntensity / max(d * d, 0.0001), lightIntensity);

    vec3 halfVector = normalize(V + wi);
    float diff = max(dot(wi, N), 0.0);
    float spec = max(dot(halfVector, N), 0.0);

    return li * (uKd * albedo * diff + uKs * pow(spec, uShininess));
}


vec3 computeLights(vec3 fragPos, vec3 albedo) {
    vec3 V = normalize(-fragPos);
    vec3 N = normalize(vFragNormals);

    vec3 totalLight = vec3(0.0);

    for (int i = 0; i < uNbLightDir; ++i) {
        totalLight += blinnPhongDirectional(uLightDir[i].position, uLightDir[i].intensity, N, V, albedo);
    }

    for (int i = 0; i < uNbLightPoint; ++i) {
        totalLight += blinnPhongPoint(uLightPoint[i].position, uLightPoint[i].intensity, N, V, albedo);
    }

    return totalLight;
}

void main() {
    vec2 uv = vec2(vFragTexCoords.x, 1.0 - vFragTexCoords.y);
    vec4 baseColor = texture(uTexture, uv);

    vec3 albedo = baseColor.rgb;
    vec3 lighting = computeLights(vFragPosition, albedo);

    vec3 ambient = vec3(0.12) * albedo;
    vec3 finalColor = ambient + lighting;

    fFragColor = vec4(finalColor, baseColor.a);
}