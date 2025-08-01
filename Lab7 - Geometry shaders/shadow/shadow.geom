#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

uniform vec3 boundingBoxMin;	// Plano Y = boundingBoxMin.y
uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewProjectionMatrixInverse;

void main( void )
{
	for( int i = 0 ; i < 3 ; i++ )	// Triangulo original
	{
		gfrontColor = vfrontColor[i];
		gl_Position = gl_in[i].gl_Position;
		EmitVertex();
	}
    EndPrimitive();

	for( int i = 0 ; i < 3 ; i++ )	//  Sombra en el plano Y
	{
		gfrontColor = vec4(0,0,0,1);
		// Busco las coordenadas x,z de la primitiva actual y le asigno como 'y' la del plano
		vec4 punto = modelViewProjectionMatrixInverse * gl_in[i].gl_Position;
		punto.y = boundingBoxMin.y;
		gl_Position = modelViewProjectionMatrix * punto;
		EmitVertex();
	}
    EndPrimitive();
}
