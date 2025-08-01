#version 330 core

in vec4 frontColor;
out vec4 fragColor;

void main()
{
    // gl_FragDepth guarda la profundidad del fragmento de 0 a 1 donde 0 es más cercano y 1 más lejano
    // gl_FragCoord.z es la profundidad del fragmento en coordenadas de pantalla de 0 a 1
    gl_FragDepth = 1.0 - gl_FragCoord.z;    // Cuanto más valor de z más resta por lo que más lejos
    fragColor = frontColor;
}
