#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;
out vec2 P;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0) * N.z;
    vtexCoord = texCoord;
    
    vec3 scaledVertex = vertex;
    scaledVertex.y *= 2.0;          // Alargamos el plano para tener un rectangulo

    // Pista de pádel
    P = vec2(vertex.x * 5.0, vertex.y * 10.0);

    gl_Position = modelViewProjectionMatrix * vec4(scaledVertex, 1.0);
}
