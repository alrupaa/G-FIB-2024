#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in float iluminacion;
uniform int mode = 2;

void main()
{
    if (mode == 1) {
        iluminacion < 0.5 ? fragColor = vec4(0.0, 0.0, 0.0, 1.0) : fragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
    else if (mode == 2) {
        // Solo trabajamos con la parte entera de las coordenadas
        ivec2 pos = ivec2(gl_FragCoord.xy);

        float newIlum;

        if (mod(pos.x, 2.0) == 0.0 && mod(pos.y, 2.0) == 0.0) { // Si coordenadas pares
            newIlum = iluminacion - 0.5;
        }
        else if (mod(pos.x, 2.0) == 1.0 && mod(pos.y, 2.0) == 1.0) { // Si coordenadas impares
            newIlum = iluminacion - 0.25;
        }
        else if (mod(pos.x, 2.0) == 0.0 && mod(pos.y, 2.0) == 1.0) { // Si x par e y impar
            newIlum = iluminacion + 0.25;
        }
        else if (mod(pos.x, 2.0) == 1.0 && mod(pos.y, 2.0) == 0.0) { // Si x impar e y par
            newIlum = iluminacion;
        }

        newIlum < 0.5 ? fragColor = vec4(0.0, 0.0, 0.0, 1.0) : fragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
}
