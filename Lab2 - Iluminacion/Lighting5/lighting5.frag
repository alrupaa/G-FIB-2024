#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 vnormal;
in vec3 vpos;

uniform vec4 matAmbient;
uniform vec4 matDiffuse;
uniform vec4 matSpecular;
uniform float matShininess;
uniform vec4 lightAmbient;
uniform vec4 lightDiffuse;
uniform vec4 lightSpecular;
uniform vec4 lightPosition;

in vec3 eyeN, eyeV, eyeL;
in vec3 worldN, worldV, worldL;

uniform bool world;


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


void main()
{
    // Escogo cómo calcular Phong en función de la variable booleana world
    if (world) fragColor = Phong(worldN, worldV, worldL);
    else fragColor = Phong(eyeN, eyeV, eyeL);
}
