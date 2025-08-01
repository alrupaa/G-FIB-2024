#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec2 vtexCoord;
out vec3 vnormal;
out vec3 vpos;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform mat4 modelViewMatrix;

// Iluminación calculada en FS, para ello se necesita enviar la normal y la posición en eye space
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    // Pasamos al FS la posición y la normal en coordenadas de vista
    vnormal = N;
    vpos = vec3(modelViewMatrix * vec4(vertex, 1.0));

    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
