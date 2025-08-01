#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float amplitude = 0.1;
uniform float frequency = 1.0;
uniform float time;
uniform float pi = 3.141592;

// Desplazamiento de vértices en dirección de la normal
void main()
{
    vec3 N = normalize(normalMatrix * normal);

    vec3 displacedVertex = vertex +  normal * amplitude * sin(2 * pi * frequency * time); // Lo desplazo respecto a la normal en coordenadas del objeto
    
    frontColor = vec4(vec3(N.z), 1.0); // Para ponerlo blanco y negro

    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(displacedVertex, 1.0);
}
