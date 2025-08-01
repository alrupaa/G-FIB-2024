#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform mat4 modelViewMatrix;
uniform mat4 modelViewMatrixInverse;

uniform vec4 lightPosition;

out vec3 eyeN, eyeV, eyeL;
out vec3 worldN, worldV, worldL;

// Iluminación en FS pero según un bool se hace en coordenadas de la cámara o del mundo
// Para ello le enviamos N, V y L en ambas coordenadas y que FS decida
void main()
{
    // Coordenadas de eye space
    eyeN = normalize(normalMatrix * normal);
    vec3 P = vec3(modelViewMatrix * vec4(vertex, 1.0));
    eyeV = -P;  // En coordenadas de la cámara es (0, 0, 0) - P pero en coordenadas del mundo esto cambia
    eyeL = lightPosition.xyz - P;

    // Coordenadas de world space
    worldN = normal; // No debo transformar la normal
    worldV = (modelViewMatrixInverse * vec4(0.0, 0.0, 0.0, 1.0)).xyz - vertex;  // Lo que hago es coger el (0, 0, 0) y pasarlo a coordenadas del mundo para luego restar el vértice que corresponde a P
    worldL = (modelViewMatrixInverse * lightPosition).xyz - vertex; // Con la luz hago lo mismo porque esta me la dan en coordenadas de la cámara desde un inicio

    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
