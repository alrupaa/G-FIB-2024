#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;
uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;

uniform int test = 0;
uniform vec3 boundingBoxMin;
uniform vec3 boundingBoxMax;
uniform vec2 mousePosition;
uniform float radius = 300;
uniform vec2 viewport;

vec2 getMousePositionWindowSpace() {
	if(test == 0) return mousePosition;
	if(test == 1) return vec2(400,520);
	if(test == 2) return vec2(600,225);
	if(test == 3) return vec2(200,375);
	return vec2(400,300);
}

void main()
{
	mat3 normalMatrix2 = transpose(inverse(mat3(modelViewMatrix)));
	vec3 normalEyeSpace = normalize(normalMatrix2 * normal);
	
	vec4 P = modelViewMatrix * vec4(vertex, 1.0);
	float diagonal = length(boundingBoxMax - boundingBoxMin);
	vec4 Pp = P + vec4(normalEyeSpace, 0.0) * diagonal * 0.03;
	
	vec4 clipSpace = modelViewProjectionMatrix * vec4(vertex, 1.0); 
	vec3 ndc = clipSpace.xyz / clipSpace.w;  // [-1, 1]
	vec2 windowVertex = (ndc.xy * 0.5 + 0.5) * viewport; // [0, viewport]
	
	float d = length(windowVertex - getMousePositionWindowSpace());
	
	float t = 0.0;
	if (d < radius * 0.05) {
		t = 1.0;
	} else if (d < radius * 0.8) {
		t = smoothstep(radius * 0.8, radius * 0.05, d); // smoothstep retorna [0, 1]
	}
	
	vec4 finalPos = mix(P, Pp, t); // interpolació lineal
	finalPos = projectionMatrix * finalPos;
	
	vec3 white = vec3(1.0);
	vec3 red = vec3(1.0,0.0,0.0);
	vec3 calculatedColor = mix(white, red, t); // interpolación lineal

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(calculatedColor,1.0) * N.z;
    vtexCoord = texCoord;
    gl_Position = finalPos;
}
