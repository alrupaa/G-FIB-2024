#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;

void main()
{
	float dist = length(vec2(vtexCoord.x - 0.5, vtexCoord.y - 0.5));	// length mide la distancia euclidiana desde el (0.0, 0.0)
    
    vec4 color = vec4(1.0);	// Blanco
    if (dist < 0.2) color = vec4(1.0, 0.0, 0.0, 1.0);	// Rojo
    fragColor = color;
}