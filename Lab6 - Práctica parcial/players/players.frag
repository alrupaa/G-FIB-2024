#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;
in vec2 P;

uniform sampler2D courtMap;
uniform sampler2D player1;
uniform int mode = 3;

uniform vec2 p1 = vec2(-3, -8);
uniform vec2 p2 = vec2(3, -8);
uniform vec2 p3 = vec2(-2, 2);
uniform vec2 p4 = vec2(2, 2);

void main()
{
    // Cada modo va sobreescribiendo algo nuevo

    fragColor = texture(courtMap, vtexCoord);  // Pintamos el campo

    if (mode >= 1) {    // Pintamos las casillas
        float px = P.x + 5.0;
        float py = P.y + 10.0;
        float fractX = fract(px);
        float fractY = fract(py); 
        if (fractX < 0.05 || fractY < 0.05) {   // Lineas que delimitan casillas
            fragColor = texture(courtMap, vtexCoord) * 1.2;
        }
    }

    if (mode == 2) {    // Dibujamos circulos en las posiciones de los jugadores
        float radiCentro = 0.4;
        float radiExterno = 0.5;

        // Mido las distancias de P a los puntos donde hay jugadores
        float distP1 = abs(length(P - p1));
        float distP2 = abs(length(P - p2));
        float distP3 = abs(length(P - p3));
        float distP4 = abs(length(P - p4));

        // Pintamos de negro los bordes
        if (distP1 <= radiExterno || distP2 <= radiExterno || distP3 <= radiExterno || distP4 <= radiExterno) {
            fragColor = vec4(0, 0, 0, 1);
        }
        // Pintamos de blanco el interior
        if (distP1 <= radiCentro || distP2 <= radiCentro || distP3 <= radiCentro || distP4 <= radiCentro) {
            fragColor = vec4(1, 1, 1, 1);
        }
    }
    else if (mode == 3) {   // Cogemos un cuadrado de 2x2 y pintamos una textura en cada uno
        vec2 distP1 = P - p1;
        vec2 distP2 = P - p2;
        vec2 distP3 = P - p3;
        vec2 distP4 = P - p4;

        // Casos en los que el jugador mira hacia arriba
        if ((distP1.x >= -1 && distP1.x <= 1) && (distP1.y >= -1 && distP1.y <= 1)) {   // Si P se encuentra dentro del rectangulo de p1
            // Normalizamos distP1 para tener coordenadas de textura [0,1]
            distP1 += 1.0;
            distP1 /= 2.0;
            vec4 color = texture(player1, distP1);  // Pintamos la textura
            if (color.r >= 0.5) fragColor = color;  // Truco para no pintar el fondo negro
        }

        if ((distP2.x >= -1 && distP2.x <= 1) && (distP2.y >= -1 && distP2.y <= 1)) {   // Si P se encuentra dentro del rectangulo de p2
            // Normalizamos distP2 para tener coordenadas de textura [0,1]
            distP2 += 1.0;
            distP2 /= 2.0;
            vec4 color = texture(player1, distP2);  // Pintamos la textura
            if (color.r >= 0.5) fragColor = color;  // Truco para no pintar el fondo negro
        }

        // Casos en los que el jugador mira hacia abajo
        if ((distP3.x >= -1 && distP3.x <= 1) && (distP3.y >= -1 && distP3.y <= 1)) {   // Si P se encuentra dentro del rectangulo de p3
            // Normalizamos distP3 para tener coordenadas de textura [0,1]
            distP3 += 1.0;
            distP3 /= 2.0;
            distP3.y = 1.0 - distP3.y;  // Invertimos la coordenada y para voltear la textura
            vec4 color = texture(player1, distP3);  // Pintamos la textura
            if (color.r >= 0.5) fragColor = color;  // Truco para no pintar el fondo negro
        }

        if ((distP4.x >= -1 && distP4.x <= 1) && (distP4.y >= -1 && distP4.y <= 1)) {   // Si P se encuentra dentro del rectangulo de p4
            // Normalizamos distP4 para tener coordenadas de textura [0,1]
            distP4 += 1.0;
            distP4 /= 2.0;
            distP4.y = 1.0 - distP4.y;  // Invertimos la coordenada y para voltear la textura
            vec4 color = texture(player1, distP4);  // Pintamos la textura
            if (color.r >= 0.5) fragColor = color;  // Truco para no pintar el fondo negro
        }
    }
}