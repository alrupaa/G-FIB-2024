#version 330 core

in vec4 frontColor;
in vec2 vtexCoord;
out vec4 fragColor;

uniform sampler2D explosion;
uniform float time;
uniform vec3 background = vec3(0.0);

void main()
{
    float unidadTiempo = time*30;
    float columna = floor(mod(unidadTiempo, 8.0));
    float fila = floor(unidadTiempo / 8.0);

    float posX = 0.0 + columna;	// primera columna
   	float posY = 1.0 + fila;	// altura de la posición 00 empezando desde debajo del 40
    vec2 texCoord = vec2(vtexCoord.x/8 + posX/8, vtexCoord.y/6 - posY/6);	// Divido para posicionarme en una parte de la textura

    // color.a * color
    vec4 exp = texture(explosion, texCoord);
    fragColor = vec4(mix(background, exp.rgb, exp.a), 1.0);
}

