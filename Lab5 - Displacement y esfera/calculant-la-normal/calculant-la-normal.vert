#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;
out vec3 eyeCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewMatrix;
uniform mat3 normalMatrix;

// Calcular la normal en FS buscando dos ejes y sacando el producto vectorial
// Los ejes los calculo en eye space ya que la normal depende de la posición de la cámara
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0);
    vtexCoord = texCoord;
    eyeCoord = (modelViewMatrix * vec4(vertex, 1.0)).xyz;	// Necesito pasarme la posición respecto a lo que ve el observador porque la perpendicularidad del plano varía según la posición de la cámara
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
