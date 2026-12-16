#version 330 core

layout(location = 0) in vec3 vVertex;
layout(location = 1) in vec3 vColor;

uniform mat4 vModel;
uniform mat4 vView;
uniform mat4 vProjection;
uniform vec3 uniformColor;
uniform bool useVertexColor;

out vec3 fragColor;

void main() {
    gl_Position = vProjection * vView * vModel * vec4(vVertex, 1.0);
    gl_PointSize = 4.0;
    fragColor = useVertexColor ? vColor : uniformColor;
}
