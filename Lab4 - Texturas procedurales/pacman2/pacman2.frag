#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;
uniform sampler2D colormap;

// Mapa de 13x13 representado como un array unidimensional
// 0 = Fantasma, 1 = Pacman, 2 = Vacío, 3 = Muro horizontal, 4 = Muro esquina, 5 = Punto amarillo
const int map[169] = int[](
    4,3,3,3,3,3,3,3,3,3,3,3,4,
    3,5,5,5,5,5,5,5,5,5,5,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,5,5,5,5,5,5,5,5,5,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,3,5,3,5,3,5,3,5,3,5,3,
    3,5,5,1,0,5,5,5,5,5,5,5,3,
    4,3,3,3,3,3,3,3,3,3,3,3,4
);


/*
    1. Busco el índice del elemento que tengo que pintar
    2. Busco exáctamente el pixel que tengo que pintar dentro de la celda con fract
    3. Utilizo el índice del elemento para buscar en la textura y luego sumo el fract para obtener el pixel exacto
    4. En caso de querer hacer giros los hago ahora
*/
void main()
{
    // Convertir coordenadas de textura a celda en la cuadrícula 13x13
    int j = int(floor(vtexCoord.x * 13.0));
    int i = int(floor((1.0 - vtexCoord.y) * 13.0)); // Invierto las coordenadas para tener que los índices altos corresponden a la parte baja.
                                                    // Si no lo hiciese la esquina inferior izquierda sería (0,0) que corresopondería a la esquina superior izquierda del mapa ya que i = 0 y j = 0

    // Validar que estamos dentro del mapa
    if (i < 0 || i >= 13 || j < 0 || j >= 13) {
        fragColor = vec4(0.0, 0.0, 0.0, 1.0); // Fuera del área de juego, hacerla negra
        return;
    }

    // Calcular el índice en el array unidimensional
    int index = i * 13 + j;
    int textureIndex = map[index];

    // Coordenadas relativas dentro de la celda (en rango [0,1])
    vec2 cellUV = fract(vtexCoord * 13.0);  // Porcentaje de la posición en la que me encuentro dentro de la celda (exáctamente en qué pixel de la celda)

    // Ajustar coordenadas de textura para seleccionar el sprite correcto
    vec2 texCoord;
    // Como hay 6 imagenes por fila, divido el índice de la textura entre 6 para normalizar entre 0 y 1, luego le suma el fract para acceder al punto exacto
    texCoord.x = (float(textureIndex) / 6.0) + (cellUV.x / 6.0);    // textureIndex / 6 selecciona la textura a pintar y cellUV.x  escoge el pixel de la textura el píxel exacto de esa textura
    texCoord.y = cellUV.y;  // La altura sigue estando entre 0 y 1, no hace falta dividir entre 6.0

    // Giro sobre los muros verticales
    if (textureIndex == 3 && i != 0 && i != 12) {
        texCoord.x = (float(textureIndex) / 6.0) + (cellUV.y / 6.0);
        texCoord.y = 1.0 - cellUV.x;
    }

    // Giros sobre las esquinas
    else if (i == 0 && j == 0) { // Esquina superior izquierda  (90 grados)     Inversión de coordenadas ++ 1 - cellUV.x
        texCoord.x = (float(textureIndex) / 6.0) + (cellUV.y / 6.0);
        texCoord.y = 1.0 - cellUV.x;
    }
    else if (i == 12 && j == 0) { // Esquina inferior izquierda (180 grados)    1 - cellUV en ambas coordenadas
        texCoord.x = ((float(textureIndex) / 6.0) + ((1.0 - cellUV.y) / 6.0));
        texCoord.y = 1.0 - cellUV.x;
    }
    else if (i == 12 && j == 12) { // Esquina inferior derecha  (270 grados)    Inversión de coordenadas ++ 1 - cellUV.y
        texCoord.x = (float(textureIndex) / 6.0) + ((1.0 - cellUV.y) / 6.0);
        texCoord.y = cellUV.x;
    }

    // Obtener el color de la textura y asignarlo a la salida
    fragColor = texture(colormap, texCoord);
}