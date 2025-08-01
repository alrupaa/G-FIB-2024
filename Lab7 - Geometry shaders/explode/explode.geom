#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;
in vec3 vnormal[];	// Me llegan los datos por triángulos

uniform mat4 modelViewProjectionMatrix;

uniform float time;
const float speed = 0.5;

void main( void )
{
	vec3 N = speed * time * (vnormal[0] + vnormal[1] + vnormal[2]) / 3;
	
	for( int i = 0 ; i < 3 ; i++ )
	{
		gfrontColor = vfrontColor[i];
		vec3 v = gl_in[i].gl_Position.xyz + N;
		gl_Position = modelViewProjectionMatrix * vec4(v, 1.0);
		EmitVertex();
	}
    EndPrimitive();
}
