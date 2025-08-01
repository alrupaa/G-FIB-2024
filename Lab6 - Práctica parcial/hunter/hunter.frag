#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord;

uniform vec2 mousePosition;
uniform vec2 viewport;
uniform sampler2D jungla;
uniform float magnific = 3;

// Función que difumina la imagen original
// retorna el color corresponent a les coordenades de textura coords.
vec4 blurImage( in vec2 coords )
{
    float Pi = 6.28318530718; // Pi*2
    float Directions = 16.0; // BLUR DIRECTIONS (Default 16.0 - More is better but slower)
    float Quality = 8.0; // BLUR QUALITY (Default 4.0 - More is better but slower)
    float Size = 10.0; // BLUR SIZE (Radius)

    vec2 Radius = Size/viewport;

    vec4 Color = texture(jungla, coords);
    for( float d=0.0; d<Pi; d+=Pi/Directions)
    {
        float cd = cos(d);
        float sd = sin(d);
		for(float i=1.0/Quality; i<=1.0; i+=1.0/Quality)
        {
			Color += texture(jungla, coords+vec2(cd,sd)*Radius*i);
        }
    }

    // Output to screen
    Color /= Quality * Directions - 15.0;
    return  Color;
}




void main()
{
    // Dibujar binoculares
    float radio = 100.0;	// Radio de los binoculares
    float grueso = 5.0;		// Cómo de grueso es el borde de los binoculares
    vec2 centroIzq = vec2(mousePosition.x - 80.0, mousePosition.y);
    vec2 centroDer = vec2(mousePosition.x + 80.0, mousePosition.y);

    // El fragmento actual lo obtenemos a partir de la coordenada de texturas y el tamaño del viewport
    vec2 pixelAct = vec2(vtexCoord.x * viewport.x, vtexCoord.y * viewport.y);

    // Por default pintamos todo difuminado
	fragColor = blurImage(vtexCoord);	// Difumina la imagen original

    // Si realmente es la posición de un binocular repintamos negro
    // tengo que desplazarlos para hacer la distancia desde el (0,0)
    float distIzq = length(vec2(pixelAct.x - centroIzq.x, pixelAct.y - centroIzq.y));
    float distDer = length(vec2(pixelAct.x - centroDer.x, pixelAct.y - centroDer.y));
    if ((distIzq > radio && distIzq < radio + grueso) || (distDer > radio && distDer < radio + grueso)) {
    	fragColor = vec4(0.0, 0.0, 0.0, 1.0);
    }

    // Si estamos dentro del binocular hacemos zoom
    if (distIzq <= radio || distDer <= radio) {
    	vec2 distFR = vec2(pixelAct.x - mousePosition.x, pixelAct.y - mousePosition.y);	// Busco el vector
    	vec2 distPR = distFR / magnific;	// Lo divido
    	vec2 P = vec2(mousePosition.x + distPR.x, mousePosition.y + distPR.y);	// Encuentro el nuevo punto
    	fragColor = texture(jungla, vec2(P.x / viewport.x, P.y / viewport.y));	// Lo paso a coord [0,1] para acceder a textura
    }


    //fragColor = texture(jungla, vtexCoord);
}



