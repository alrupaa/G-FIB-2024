#version 330 core

in vec4 frontColor;
out vec4 fragColor;
uniform int n = 2; 

void main()
{
	if (mod(gl_FragCoord.y-0.5, float(n)) != 0) discard;	// La esquina inferior izq tiene coord(0.5,0.5) así que le sumo un offset para tener valores enteros y poder hacer el módulo correctamente
    fragColor = frontColor;
}