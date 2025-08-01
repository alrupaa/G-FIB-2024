#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;

out vec2 st;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform sampler2D heightMap;
uniform float scale = 0.05;

// Generamos alturas en la imagen de Australia elevando los vértices
void main()
{
    vec3 N = normalize(normalMatrix * normal);

    st = 0.49 * vertex.xy + vec2(0.5);
    float displ = scale * texture(heightMap, st).r; // Accedemos al desplazamiento
    // Sumamos el desplazamiento dirección la normal para elevar los vértices
    gl_Position = modelViewProjectionMatrix * vec4(vertex + displ * normal, 1.0);
}
