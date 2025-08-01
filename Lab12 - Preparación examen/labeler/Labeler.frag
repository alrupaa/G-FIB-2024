#version 330 core

in vec4 gfrontColor;
in vec2 texCoords; // Coordenades de textura rebudes del GS
out vec4 fragColor;

in vec2 gTexCoord;
in float isSquare;

void main()
{
    fragColor = gfrontColor; // Inicialitzem amb el color del front

    if (isSquare == 1.0) {   // Si el fragmento actual pertenece a uno de los rectángulos amarillos
        
        // Coordenades de textura en [0, 7]
        float x = gTexCoord.x;
        float y = gTexCoord.y;

        // Definim la forma de la "F" negra
        bool isBlack = (
            (x >= 2.0 && x <= 3.0 && y >= 1.0 && y <= 6.0) || // Pilar vertical
            (x >= 2.0 && x <= 4.0 && y >= 3.0 && y <= 4.0) || // Barra superior horitzontal
            (x >= 2.0 && x <= 5.0 && y >= 5.0 && y <= 6.0)    // Barra central horitzontal
        );

        // Assignem el color segons la condició
        fragColor = isBlack ? vec4(0.0, 0.0, 0.0, 1.0) : vec4(1.0, 1.0, 0.0, 1.0); // Negre per a la "F", groc per al fons
    }
}
