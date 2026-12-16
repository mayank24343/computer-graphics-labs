#version 330 core

// Vertex Attributes
layout(location = 0) in vec3 vVertex;
layout(location = 1) in vec3 vColor;

// MVP Transformation Matrices
uniform mat4 vModel;
uniform mat4 vView;
uniform mat4 vProjection;

// Varying output to fragment shader
out vec3 fragColor;

void main() {
    gl_Position = vProjection * vView * vModel * vec4(vVertex, 1.0);
    fragColor = vColor;
}
