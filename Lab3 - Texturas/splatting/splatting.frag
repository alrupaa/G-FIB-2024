#version 330 core

in vec2 vtexCoord;
out vec4 fragColor;

uniform sampler2D noise0;
uniform sampler2D rock1;
uniform sampler2D grass2;

void main()
{
    float r = texture(noise0, vtexCoord).r; // Si el ruido es 0, la textura es roca, si es 1, es pasto, si es un valor intermedio hace una mezcla
    fragColor = mix(texture(rock1, vtexCoord), texture(grass2, vtexCoord), r);  // Si el ruido es menor a 1, mezclo el color del pasto con el de la roca donde 0 es roca pura y 1 es pasto puro
}
