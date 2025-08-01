#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

// Interpolación de colores con 5 colores distintos en función de la altura en coordenadas NDC
void main()
{
    vec3 N = normalize(normalMatrix * normal);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);

    vec3 red = vec3(1.0, 0.0, 0.0);
    vec3 yellow = vec3(1.0, 1.0, 0.0);
    vec3 green = vec3(0.0, 1.0, 0.0);
    vec3 cian = vec3(0.0, 1.0, 1.0);
    vec3 blue = vec3(0.0, 0.0, 1.0);

    // Divido entre coordenada w para pasar a NDC
    vec3 pos = vec3(gl_Position.x/gl_Position.w, gl_Position.y/gl_Position.w, gl_Position.x/gl_Position.w);

    float my_y = pos.y - (-1);
    my_y = (my_y / 2.0) * 4.0;
    vec3 newColor;

    if (pos.y < -1.0) newColor = red;
    else if (pos.y < -0.5) newColor = mix(red, yellow, fract(my_y));
    else if (pos.y < 0.0) newColor = mix(yellow, green, fract(my_y));
    else if (pos.y < 0.5) newColor = mix(green, cian, fract(my_y));
    else if (pos.y < 1.0) newColor = mix(cian, blue, fract(my_y));
    else newColor = blue;

    frontColor = vec4(newColor, 1.0);
}
