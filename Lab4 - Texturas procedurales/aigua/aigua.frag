#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;

uniform sampler2D fons; // Roca
uniform sampler2D noise1; // Efecto de agua
uniform float time;

// Alteración de las coordenadas de textura para simular el efecto de agua

void main()
{
    // Accedemos la coordenada de textura del ruido en función del tiempo
    vec2 noiseCoord = vtexCoord;
    noiseCoord.x += time * 0.08;
    noiseCoord.y += time * 0.07;
    vec4 noise = texture(noise1, noiseCoord);

    vec2 pertorbacio = vec2(noise.r * 0.003, noise.g * -0.005);
    vec2 newCoord = vtexCoord + pertorbacio;
    
    fragColor = texture(fons, newCoord);
}
