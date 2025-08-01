#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;
uniform float n;

void main()
{
	vec4 color = vec4(0.8);	// gris claro
	if (mod(floor(vtexCoord.x * n), 2.0) != mod(floor(vtexCoord.y * n), 2.0)) color = vec4(0.0, 0.0, 0.0, 1.0);	// color negro
    fragColor = color;
}