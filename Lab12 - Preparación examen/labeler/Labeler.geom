#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 7) out;

out vec2 gTexCoord;
out float isSquare;

in vec4 vfrontColor[];
out vec4 gfrontColor;

uniform float size = 0.07;
uniform float depth = -0.01;

void main(void)
{
	// Dibujar el triángulo original
	for (int i = 0; i < 3; i++)
	{
		gTexCoord = vec2(0.0);	// No se usa
		isSquare = 0.0; // No es un cuadrado
		gfrontColor = vfrontColor[i];
		gl_Position = gl_in[i].gl_Position;
		EmitVertex();
	}
	EndPrimitive();

	// Calcular el centro del triángulo en NDC
	vec3 P1 = gl_in[0].gl_Position.xyz / gl_in[0].gl_Position.w;
	vec3 P2 = gl_in[1].gl_Position.xyz / gl_in[1].gl_Position.w;
	vec3 P3 = gl_in[2].gl_Position.xyz / gl_in[2].gl_Position.w;

	vec3 centro = (P1 + P2 + P3) / 3.0;

	// Dibujar el rectángulo centrado en el triángulo
	gfrontColor = vec4(1.0, 1.0, 0.0, 1.0); // Amarillo para el fondo del rectángulo
	isSquare = 1.0;

	gTexCoord = vec2(0.0, 0.0);
	gl_Position = vec4(centro.x - size, centro.y - size, centro.z + depth, 1.0);
	EmitVertex();

	gTexCoord = vec2(7.0, 0.0);
	gl_Position = vec4(centro.x + size, centro.y - size, centro.z + depth, 1.0);
	EmitVertex();

	gTexCoord = vec2(0.0, 7.0);
	gl_Position = vec4(centro.x - size, centro.y + size, centro.z + depth, 1.0);
	EmitVertex();

	gTexCoord = vec2(7.0, 7.0);
	gl_Position = vec4(centro.x + size, centro.y + size, centro.z + depth, 1.0);
	EmitVertex();

	EndPrimitive();
}
