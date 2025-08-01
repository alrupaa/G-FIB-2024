#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float time;

// Rotación en torno al eje Y pero en función de la altura del vértice gira más o menos
void main()
{
    float angle = 0.4 * sin(time) * vertex.y;   // sin(time) varía entre -1 y 1
                                                // vertex.y hace que gire más o menos en función de la altura del vértice actual
    mat3 rot = mat3(
        vec3(cos(angle), 0.0, sin(angle)),
        vec3(0.0, 1.0, 0.0),
        vec3(-sin(angle), 0.0, cos(angle))
    );

    vec3 transformedVertex = vertex * rot;

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(transformedVertex, 1.0);
}
