#version 330 core

flat   in vec3 vFlatColor;
uniform int shadingMode;   // 0 = flat, 1 = Gouraud, 2 = Phong 
out vec4 fragColor;

in vec3 vGouraudColor;  
in vec3 vVertexF;  // vertex position in model space
in vec3 vNormalF;  // vertex normal in model space

uniform mat4 vModel;
uniform mat4 vView;
uniform mat4 vProjection;

uniform vec3 lpos_world;  // light position in world space
uniform vec3 eye_normal;  // treated as camera/eye position in world space

vec3 Ls = vec3(1.0, 1.0, 1.0);
vec3 Ld = vec3(0.7, 0.7, 0.7);
vec3 La = vec3(0.6, 0.3, 0.4);
const float Ka = 0.8;        // ambient coeff
const float Kd = 0.8;        // diffuse coeff
const float Ks = 0.4;        // specular coeff
const float Shininess = 32.0;

void main() {
    vec3 finalColor;
    if (shadingMode == 0) {
        finalColor = vFlatColor;
    } else if (shadingMode == 1) {
        finalColor = vGouraudColor;
    } else if (shadingMode == 2) {
        // compute for each fragment 
        // World-space position & normal
        vec4 worldPos4 = vModel * vec4(vVertexF, 1.0);
        vec3 worldPos  = worldPos4.xyz;

        // Normal transform
        mat3 normalMat = mat3(transpose(inverse(vModel)));
        vec3 N = normalize(normalMat * vNormalF);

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

        finalColor = Ia + Id + Is;
    }

    fragColor = vec4(finalColor, 1.0);
}
