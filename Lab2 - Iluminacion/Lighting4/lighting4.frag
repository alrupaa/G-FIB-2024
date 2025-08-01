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
    // Importante normalizar todo antes de hacer los cálculos
    vec3 N = normalize(vnormal);    
    vec3 V = normalize(-vpos);
    vec3 L = normalize(lightPosition.xyz - vpos);
    fragColor = Phong(N, V, L);
}
