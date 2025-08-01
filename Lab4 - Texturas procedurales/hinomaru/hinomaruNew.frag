#version 330 core

in vec4 frontColor;
in vec2 vtexCoord;
out vec4 fragColor;

/*
float aastep(float threshold, float x)
{
    float width = 0.7*length(vec2(dFdx(x), dFdy(x)));
    return smoothstep(threshold-width, threshold+width, x);
}
*/

void main()
{
    float d=length(vec2(vtexCoord.x-0.5, vtexCoord.y-0.5));
    fragColor=vec4(1.0, vec2(step(0.2, d)), 1.0);   // Step devuelve 1 si d es mayor que 0.2 y 0 en caso contrario
}