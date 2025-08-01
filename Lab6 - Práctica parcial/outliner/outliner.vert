#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

out vec3 normalRotadaEye;
out vec3 vertexRotadoEye;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;
uniform mat4 modelViewMatrix;

void main()
{
    vtexCoord = texCoord;

    // Matriz de rotación
    mat4 rotacion = mat4(
        vec4(1.0, 0.0, 0.0, 0.0),
        vec4(0.0, cos(0.5), -sin(0.5), 0.0),
        vec4(0.0, sin(0.5), cos(0.5), 0.0),
        vec4(0.0, 0.0, 0.0, 1.0)
    );

    // Rotar la normal y el vértice
    vec3 normalRotada = (rotacion * vec4(normal, 0.0)).xyz;
    vec3 vertexRotado = (rotacion * vec4(vertex, 1.0)).xyz;

    // Transformar a coordenadas del observador
    normalRotadaEye = normalize(normalMatrix * normalRotada);
    vertexRotadoEye = (modelViewMatrix * vec4(vertexRotado, 1.0)).xyz;

    // Posición final del vértice
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
