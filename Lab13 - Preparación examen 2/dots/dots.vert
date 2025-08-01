#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;

out vec4 vfrontColor;
out vec3 N;
out vec3 vP; // posición en object space

uniform mat3 normalMatrix;

void main()
{
    N = normalize(normalMatrix * normal);
    vfrontColor = vec4(color, 1.0) * N.z;
    vP = vertex;
    gl_Position = vec4(vertex, 1.0); // object space
}