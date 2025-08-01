#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

uniform vec3 boundingBoxMin;	// Plano Y = boundingBoxMin.y
uniform vec3 boundingBoxMax;
uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewProjectionMatrixInverse;

void main( void )
{
	if (gl_PrimitiveIDIn == 0) {	// Base cian bajo el objeto
		float R = length(boundingBoxMin - boundingBoxMax) / 2.0;
		vec3 centro = (boundingBoxMax + boundingBoxMin) / 2.0;
		float y = boundingBoxMin.y - 0.01;

		// Primer triangulo
		gfrontColor = vec4(0,1,1,1);
		gl_Position = modelViewProjectionMatrix * vec4(centro.x + R, y, centro.z + R , 1);
		EmitVertex();

		gfrontColor = vec4(0,1,1,1);
		gl_Position = modelViewProjectionMatrix * vec4(centro.x + R, y, centro.z - R , 1);
		EmitVertex();

		gfrontColor = vec4(0,1,1,1);
		gl_Position = modelViewProjectionMatrix * vec4(centro.x - R, y, centro.z + R , 1);
		EmitVertex();

		gfrontColor = vec4(0,1,1,1);
		gl_Position = modelViewProjectionMatrix * vec4(centro.x - R, y, centro.z - R , 1);
		EmitVertex();

		EndPrimitive();
	}

	// Objeto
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