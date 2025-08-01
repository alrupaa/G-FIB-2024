#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 texCoord;
in vec3 normalRotadaEye;
in vec3 vertexRotadoEye;

uniform int mode = 3;

void main()
{
    if (mode == 0) {    // El color es la iluminación básica
        fragColor = vec4(vec3(normalRotadaEye.z), 1.0);
    }
    else if (mode == 1) {   // Parto de un color blanco o negro y luego lo hago un poco amarillento
        vec4 color;
        if (normalRotadaEye.z > 0.4) color = vec4(1.0, 1.0, 1.0, 1.0);
        else color = vec4(0.0, 0.0, 0.0, 1.0);
        color.z *= 0.9;
        fragColor = color;
    }
    else if (mode >= 2) {
        // Vector unitario en dirección a la cámara
        vec3 V = normalize(-vertexRotadoEye);

        vec4 color;
        // Si N*V > 0.4
        if (dot(normalRotadaEye,V) > 0.4) color = vec4(1.0, 1.0, 1.0, 1.0);
        else color = vec4(0.0, 0.0, 0.0, 1.0);
        color.x *= 0.8;
        fragColor = color;

        if (mode == 3) {    // Pequeña modificación aportada por el modo 3 al modo 2
            // Simula el efecto de un brillo con una marca blanca
            if (dot(normalRotadaEye,V) > 0.95) fragColor = vec4(1.0, 1.0, 1.0, 1.0);
        }
    }
}
