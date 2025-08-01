#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

// Invertir el eje Z para ver lo que se encuentra más lejos
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0) * abs(N.z);
    vtexCoord = texCoord;

    vec4 pos = modelViewProjectionMatrix * vec4(vertex, 1.0);
    // Le cambio el signo a la coordenada z en coordenadas de clip para invertir el eje z desde la cámara
    pos.z = -pos.z;
    gl_Position = pos;
}
