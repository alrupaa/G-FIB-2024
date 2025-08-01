#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord;

uniform sampler2D colormap;

const int map[225] = int[](
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
	-1,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,2 ,-1,
	-1,13,13,13,13,13,13,13,13,13,13,13,13,13,-1,
	-1,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,9 ,-1,
	-1,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,5 ,-1,
	-1,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,-1,
	-1,12,12,12,12,12,12,12,12,12,12,12,12,12,-1,
	-1,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,8 ,-1,
	-1,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,-1,
	-1,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,-1,
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
	-1,3 ,-1,-1,-1,3 ,-1,-1,-1,3 ,-1,-1,-1,3 ,-1,
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
	-1,-1,-1,-1,-1,-1,7 ,-1,-1,-1,-1,-1,-1,-1,-1,
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
);

void main()
{
    int i = int(floor((1.0 - vtexCoord.y) * 15.0));	// Busco fila
    int j = int(floor(vtexCoord.x * 15.0));			// Busco columna
    
	    // Validar que estamos dentro del mapa
    if (i < 0 || i >= 15 || j < 0 || j >= 15) {
        fragColor = vec4(0.0, 0.0, 0.0, 1.0); // Fuera del área de juego, hacerla negra
        return;
    }

	int spriteId = map[i*15 + j];

	// Si no hay que pintar nada, fondo del mapa
    if (spriteId == -1) {	// Fondo del mapa
    	fragColor = vec4(0.0, 0.0, 0.0, 1.0);
		return;
    }

	vec2 cellUV = fract(vtexCoord * 15.0);	// Porcentaje de la posición en la que me encuentro dentro de la celda (exáctamente en qué pixel de la celda)

	vec2 texCoord;
	texCoord.x = (mod(float(spriteId), 4.0) / 4.0) + (cellUV.x / 4.0); // mod(spriteId, 4) para obtener la columna del sprite
	texCoord.y = (floor(float(spriteId) / 4.0) / 4.0) + (cellUV.y / 4.0); // floor(spriteId / 4) para obtener la fila del sprite

	fragColor = texture(colormap, texCoord);	// Busco el color en la textura
}