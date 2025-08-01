#version 330 core

layout (location = 0) in vec3 vertex;

out vec4 frontColor;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;
uniform mat4 modelViewMatrix;

uniform sampler2D positionMap;
uniform sampler2D normalMap1;
uniform int mode = 3;

// Para cálculos de iluminación
uniform vec4 lightAmbient;
uniform vec4 lightDiffuse;
uniform vec4 lightSpecular;
uniform vec4 lightPosition;

uniform vec4 matAmbient;
uniform vec4 matDiffuse;
uniform vec4 matSpecular;
uniform float matShininess;

vec4 Phong(vec3 N, vec3 V, vec3 L, vec3 P) {    // P guarda el color original de la textura
    vec3 R = normalize(2.0 * N * dot(N, L) - L);
    
    float NdotL = max(dot(N, L), 0.0);
    float RdotV = max(dot(R, V), 0.0);
    
    float Idiff = NdotL;
    float Ispec = 0.0;
    if (NdotL > 0) Ispec = pow(RdotV, matShininess);
    
   vec4 diffuseColor = mode == 3 ? vec4(P, 1.0) : matDiffuse;  
    // Escalamos P a [0,1] para evitar colores extraños

    return lightAmbient * matAmbient + lightDiffuse * diffuseColor * Idiff + lightSpecular * matSpecular * Ispec;
}

// Dibujar modelo cuyas posiciones y normales están en 2 texturas
void main()
{
    // Pasamos las coordenadas xy [-1, 1] a coordenadas de textura [0.004, 0.996]
    vec2 st = 0.5 * vertex.xy + vec2(0.5);  // [0, 1]
    st = 0.004 + 0.992 * st;                // [0.004, 0.996]

    vec3 position = texture(positionMap, st).xyz;   // Posición del vértice P en object space
    vec3 normal = texture(normalMap1, st).xyz;      // Normal del vértice N en object space [0, 1]

    // Debemos transformar primero la normal para abarcar el rango [-1, 1]
    normal = 2.0 * normal - vec3(1.0);  // Primero creamos la distancia del rango multiplicando x2 y luego desplazamos

    vec3 N = normalize(normalMatrix * normal);  // Normal en Eye Space

    // Según el modo el color tendrá un valor distinto
    if (mode == 0) {

        frontColor = vec4(position, 1.0);
        
    } else if (mode == 1) {

        frontColor = vec4(position, 1.0) * N.z;

    } else {

        vec3 P = vec3(modelViewMatrix * vec4(position, 1.0));    // Posición del vértice P en Eye Space!!!
        vec3 V = normalize(-P);
        vec3 L = normalize(lightPosition.xyz - P);

        if (mode == 2) {

            frontColor = Phong(N, V, L, position);

        }
        else {

            frontColor = Phong(N, V, L, position);
            // A la hora de enviar el color original de la textura no debo modificarlo ni nada sino simplemente enviarle la posición
            // del vértice que también corresponde al color original de la textura

        }
        
    }

    gl_Position = modelViewProjectionMatrix * vec4(position, 1.0);
}
