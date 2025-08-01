#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform int tiles = 8;

// Multiplicar textura para que se repita haciéndola más pequeña
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    vtexCoord = texCoord*tiles;	// Al multiplicar no estira la textura sino que rellena los nuevos huecos con la textura multiplicada
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}

