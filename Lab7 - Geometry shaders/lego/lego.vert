#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 vfrontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

const vec3 basicColors[5] = vec3[5] (
    vec3(1.0, 0.0, 0.0), // red
    vec3(1.0, 1.0, 0.0), // yellow
    vec3(0.0, 1.0, 0.0), // green
    vec3(0.0, 1.0, 1.0), // cyan
    vec3(0.0, 0.0, 1.0)  // blue
);

vec3 paint() {
    vec3 newColor = basicColors[0];
    float min = distance(color, basicColors[0]);
    for (int i = 1; i < 5; i++) {
        float d = distance(color, basicColors[i]);
        if (d < min) {
            min = d;
            newColor = basicColors[i];
        }
    }
    return newColor;
}

void main()
{
    vfrontColor = vec4(paint(), 1.0);
    vtexCoord = texCoord;
    gl_Position = vec4(vertex, 1.0);
}
