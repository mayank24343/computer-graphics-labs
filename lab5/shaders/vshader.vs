#version 330 core

layout(location = 0) in vec3 vVertex;
layout(location = 1) in vec3 vNormal;

uniform mat4 vModel;
uniform mat4 vView;
uniform mat4 vProjection;

uniform vec3 lpos_world;  // light position in world space
uniform vec3 eye_normal;  // treated as camera/eye position in world space

flat out vec3 vFlatColor; 
out vec3 vNormalF;
out vec3 vVertexF;
out vec3 vGouraudColor;

vec3 Ls = vec3(1.0, 1.0, 1.0);
vec3 Ld = vec3(0.7, 0.7, 0.7);
vec3 La = vec3(0.6, 0.3, 0.4);
const float Ka = 0.8;        // ambient coeff
const float Kd = 0.8;        // diffuse coeff
const float Ks = 0.4;        // specular coeff
const float Shininess = 32.0;

void main() {
    // World-space position & normal
    vec4 worldPos4 = vModel * vec4(vVertex, 1.0);
    vec3 worldPos  = worldPos4.xyz;

    // Normal transform
    mat3 normalMat = mat3(transpose(inverse(vModel)));
    vec3 N = normalize(normalMat * vNormal);

    // Lighting directions
    vec3 L = normalize(lpos_world - worldPos);
    vec3 V = normalize(eye_normal - worldPos);
    vec3 H = normalize(L + V);

    // Blinn-Phong per-vertex lighting
    float NdotL = max(dot(N, L), 0.0);
    float NdotH = max(dot(N, H), 0.0);

    vec3 Ia = Ka * La;
    vec3 Id = Kd * Ld * NdotL;
    vec3 Is = Ks * Ls * pow(NdotH, Shininess);

    vec3 color = Ia + Id + Is;

    vFlatColor = color;
    vGouraudColor = color;
    // Final position
    vNormalF = vNormal;
    vVertexF = vVertex;
    gl_Position = vProjection * vView * worldPos4;
}
