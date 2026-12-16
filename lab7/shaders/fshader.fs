#version 330 core

// Interpolated color from vertex shader
in vec3 fragColor;

out vec4 outColor;

void main() {
    outColor = vec4(fragColor, 1.0);
}
