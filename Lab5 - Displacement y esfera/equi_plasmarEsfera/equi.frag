#version 330 core

in vec4 frontColor;
out vec4 fragColor;

uniform sampler2D tex;
in vec3 objectCoord;

/*
    x = cos(phi)*cos(theta)
    y = sin(phi)
    z = cos(phi)*sin(theta)

    phi = pi * (t - 0.5) = asin(y)
    theta = 2 * pi * s = atan(x, z)
*/
void main()
{
    // Cálculamos (s, t) a partir de (x, y, z)
    float x = objectCoord.x;
    float y = objectCoord.y;
    float z = objectCoord.z;

    float theta = atan(x, z);
    float phi = asin(y);

    float s = 0.25 - theta / (3.14159265 * 2);  // 0.25 es el desplazamiento para girar la textura 90 grados en el eje x
    float t = phi / 3.14159265 + 0.5;           // 0.5 sería 180 grados, 0.75 sería 270 grados

    // Cálculamos la textura
    fragColor = texture(tex, vec2(s, t));
}
