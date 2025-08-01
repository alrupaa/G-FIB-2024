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

// Expandir modelo rápidamente durante 0.5 segundos y luego comprimirlo lentamente durante 3 segundos
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(vec3(N.z),1.0);
    vtexCoord = texCoord;

    float scale;
    float t = mod(time, 3.5);   // Tiempo normalizado para trabajar con el ciclo de 3.5 segundos

    // Fase de expansión del modelo (duración 0.5 segundos)
    if (t <= 0.5) {
        float paramIterp = (t/0.5) * (t/0.5) * (t/0.5);
        scale = mix(0.0, 1.0, paramIterp);
    }

    // Fase de compresión del modelo (duración 3 segundos)
    else {
        t -= 0.5; // Le quitamos la parte de la fase de expansión
        t = 3.0 - t; // Invertimos el tiempo para que la compresión sea inversa a la expansión
        t /= 3.0;   // Normalizamos el tiempo para que vaya de 0 a 1
        scale = mix(0.0, 1.0, t);
    }

    gl_Position = modelViewProjectionMatrix * vec4(vertex * scale, 1.0);
}
