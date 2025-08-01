#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float time;
uniform float speed = 0.5;

// Rotación sobre el eje y
void main()
{
    // El ángulo es en radianes
    mat3 rotation = mat3(
        vec3(cos(time * speed), 0.0, sin(time * speed)),
        vec3(0.0, 1.0, 0.0),
        vec3(-sin(time * speed), 0.0, cos(time * speed))
    );

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0);   // Para quitarle el sombreado no multiplicar por N.z
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex * rotation, 1.0); // Según por qué lado multiplique gira en un sentido u otro
}
