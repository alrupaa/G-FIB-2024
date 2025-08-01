#version 330 core

layout(location = 0) in vec3 vertex;
layout(location = 1) in vec3 color;
uniform mat4 modelViewProjectionMatrix;
uniform vec3 boundingBoxMin;
uniform vec3 boundingBoxMax;
out vec4 vColor;

void main() {
	vColor = vec4(color, 1.0);
	vec3 scaleVec = boundingBoxMax - boundingBoxMin;	// Caja contenedora real
	vec3 pos = boundingBoxMin + vertex * scaleVec;		// Multiplica el vértice de la caja contenedora normalizada por el escalado y lo traslada + boundingBoxMin
  gl_Position = modelViewProjectionMatrix * vec4(pos, 1.0);			// Como la caja normalizada va de 0 a 1 si le sumo la escala al boundingBoxMin tengo la posición exacta
};