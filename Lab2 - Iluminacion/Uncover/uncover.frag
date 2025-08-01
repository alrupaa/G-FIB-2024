#version 330 core

in vec4 frontColor;
out vec4 fragColor;

uniform float time;
in float posX;

void main()
{
    if (posX > -1.0 + time) discard;    // Las coordenadas NDC van de -1 a 1 por lo que el punto más a la izquierda es -1
    fragColor = frontColor;
}
