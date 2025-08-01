#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform mat4 modelViewMatrix;
uniform vec4 matAmbient;
uniform vec4 matDiffuse;
uniform vec4 matSpecular;
uniform float matShininess;
uniform vec4 lightAmbient;
uniform vec4 lightDiffuse;
uniform vec4 lightSpecular;
uniform vec4 lightPosition;

vec4 Phong(vec3 N, vec3 V, vec3 L) {
    V = normalize(V);
    L = normalize(L);

    // Componente ambiente
    vec4 luz = matAmbient * lightAmbient;

    // Componente difusa
    float NdotL = max(dot(N, L), 0.0);
    luz += matDiffuse * lightDiffuse * NdotL;

    // Componente especular
    vec3 R = normalize(reflect(-L, N));
    float RdotV = max(dot(R, V), 0.0);
    float shin = 0;
    if (NdotL > 0.0) {  // Solo iluminamos si el objeto se encuentra delante
        shin = pow(RdotV, matShininess);
    }
    luz += matSpecular * lightSpecular * shin;

    return luz;
}

// Iluminación en VS
void main()
{
    // Calcular N
    vec3 N = normalize(normalMatrix * normal);
    // Calcular V
    vec3 P = vec3(modelViewMatrix * vec4(vertex, 1.0)); // Posición del vértice en el espacio de vista para calcular V
    vec3 V = -P; // (0.0, 0.0, 0.0) - P para obtener el vector de vista
    // Calcular L
    vec3 L = lightPosition.xyz - P;

    // Calculamos color
    frontColor = Phong(N, V, L);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
