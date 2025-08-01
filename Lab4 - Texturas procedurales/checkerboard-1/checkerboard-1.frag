#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;

void main()
{
	vec4 color = vec4(0.8);	// gris claro
	// Si no comparten paridad entonces es negro
	if (mod(floor(vtexCoord.x * 8.0), 2.0) != mod(floor(vtexCoord.y * 8.0), 2.0)) color = vec4(0.0, 0.0, 0.0, 1.0);	// color negro
    fragColor = color;
}