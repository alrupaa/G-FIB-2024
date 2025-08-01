#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;

uniform sampler2D hole;

uniform float R = 0.2; // Radi del cercle central
uniform int N = 3;     // Nombre de repeticions

void main()
{
    vec2 st = vtexCoord; // Coordenades de textura
    vec2 center = vec2(0.5, 0.5); // Centre de l'objecte (en espai de textura)

    // Iterem per aplicar les transformacions segons el valor de N
    for (int i = 0; i < N; i++) {
        float dist = length(st - center); // Distància al centre

        if (dist < R) {
            // Escalem les coordenades de textura per repetir la part central
            st = center + (st - center) / R;    // Por cada iteración la distancia al centro se hace más pequeña
        } else {
            break; // Si estem fora del cercle central, sortim del bucle
        }
    }

    // Apliquem la textura amb les coordenades transformades
    fragColor = texture(hole, st);
}
