#version 330 core

in vec3 vcolor;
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

uniform int NUM = 5; // Número de luces

uniform vec3 boundingBoxMin;
uniform vec3 boundingBoxMax;
uniform mat4 modelViewMatrix;

uniform float decay = 6.0; // Decaimiento de la luz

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

    vec4 lightPosition = vec4(0.0);
    vec3 luzFinal = vec3(0.0);
    for (int i = 0; i <= NUM; ++i) {
        for (int j = 0; j <= NUM; ++j) {   // Creamos una malla de luces dentro de la bounding box según el número de luces
            for (int k = 0; k <= NUM; ++k) {
                lightPosition.xyz = vec3(
                    boundingBoxMin.x + (boundingBoxMax.x - boundingBoxMin.x) * float(i) / float(NUM),
                    boundingBoxMin.y + (boundingBoxMax.y - boundingBoxMin.y) * float(j) / float(NUM),
                    boundingBoxMin.z + (boundingBoxMax.z - boundingBoxMin.z) * float(k) / float(NUM)
                );
                lightPosition.w = 1.0; // Luz puntual

                // Transformamos la posición de la luz al espacio de vista
                lightPosition = modelViewMatrix * lightPosition;

                vec3 L = normalize(lightPosition.xyz - vpos);

                luzFinal += Phong(N, V, L).rgb * exp(-decay * abs(length(lightPosition.xyz - vpos)));   // Aplicamos el decaimiento de la luz
                                                                                                        // length mide la distancia entre el punto y la luz
            }  
        }
    }

    fragColor = vec4(luzFinal, 1.0); // Aplicamos el color del material
}