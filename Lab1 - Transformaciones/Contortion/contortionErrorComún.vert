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

void main()
{
    vec3 TransformedVertex = vertex;
    if (vertex.y >= 0.5) {  // Solo roto los vértices de arriba

        TransformedVertex -= vec3(0.0, 0.5, 0.0); // No puedo aplicar una trasformación con una simple resta, debo usar matrices de transformación

        float angle = (TransformedVertex.y - 0.5) * sin(time);
        mat3 rot = mat3(
            vec3(1.0, 0.0, 0.0),
            vec3(0.0, cos(angle), -sin(angle)),
            vec3(0.0, sin(angle), cos(angle))
        );
        TransformedVertex = TransformedVertex * rot;

        TransformedVertex += vec3(0.0, 0.5, 0.0);
    }

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(TransformedVertex, 1.0);
}
