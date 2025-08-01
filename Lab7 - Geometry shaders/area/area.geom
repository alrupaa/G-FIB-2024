#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewMatrix;

const vec4 RED = vec4(1.0, 0.0, 0.0, 1.0);
const vec4 YELLOW = vec4(1.0, 1.0, 0.0, 1.0);	

const float areamax = 0.0005;

out vec4 gfrontColor;

void main( void )
{
	// Necesito los vértices en eye space
	vec3 V1 = (modelViewMatrix * gl_in[0].gl_Position).xyz;
	vec3 V2 = (modelViewMatrix * gl_in[1].gl_Position).xyz;
	vec3 V3 = (modelViewMatrix * gl_in[2].gl_Position).xyz;

	// Cojo dos de los lados del triángulo para calcular el area de un paralelogramo y divido entre 2 para obtener la del triángulo
	vec3 U = V2 - V1;
	vec3 V = V3 - V1;

	// Módulo del producto vectorial
	float area = length(cross(U, V)) / 2.0;
	area /= areamax;

	vec4 color = mix(RED, YELLOW, fract(area));
	if (area > 1.0) color = YELLOW;
	
	for (int i = 0; i < 3; i++)
	{
		gl_Position = modelViewProjectionMatrix * gl_in[i].gl_Position;
		gfrontColor = color;
		EmitVertex();
	}
	EndPrimitive();
}
