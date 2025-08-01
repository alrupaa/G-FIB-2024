#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord;

uniform bool classic;

void main()
{
	float dist = length(vec2(vtexCoord.x - 0.5, vtexCoord.y - 0.5));
    
    vec4 color = vec4(1.0);	// Blanco
    if (dist < 0.2) color = vec4(1.0, 0.0, 0.0, 1.0);	// Rojo
    
    if (!classic) {	// Añado las franjas rojas
    	if (dist >= 0.2) {	// Exterior del círculo central
    		// Fórmula en la documentación del ejercicio
    		vec2 u = vec2(vtexCoord.x - 0.5, vtexCoord.y - 0.5);
    		float angle = atan(u.y, u.x);
    		if (mod(angle*16.0/3.14159 + 0.5, 2) < 1) color = vec4(1.0, 0.0, 0.0, 1.0);	// Rojo
    		
    	}
    }
    
    fragColor = color;
}