#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform vec3 boundingBoxMin;
uniform vec3 boundingBoxMax;

// Interpolación de colores con 5 colores distintos en función de la altura
void main()
{
    vec3 N = normalize(normalMatrix * normal);

    // Caja contenedora
    float ymin = boundingBoxMin.y;
    float ymax = boundingBoxMax.y;

    vec3 red = vec3(1.0, 0.0, 0.0);
    vec3 yellow = vec3(1.0, 1.0, 0.0);
    vec3 green = vec3(0.0, 1.0, 0.0);
    vec3 cian = vec3(0.0, 1.0, 1.0);
    vec3 blue = vec3(0.0, 0.0, 1.0);

    float h = ymax - ymin;              // Altura total
    float my_y = vertex.y - ymin;       // Altura del vértice
    float dif = (ymax - ymin) / 4.0;    // Altura de cada sección
    float my_h = (my_y / h) * 4.0;      // Altura normalizada entre 0 y 4
    vec3 newColor;

    if (vertex.y < ymin + dif) newColor = mix(red, yellow, fract(my_h));
    else if (vertex.y < ymin + 2*dif) newColor = mix(yellow, green, fract(my_h));
    else if (vertex.y < ymin + 3*dif) newColor = mix(green, cian, fract(my_h));
    else if (vertex.y < ymin + 4*dif) newColor = mix(cian, blue, fract(my_h));
    else newColor = blue;

    frontColor = vec4(newColor, 1.0);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
