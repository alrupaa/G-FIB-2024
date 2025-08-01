#version 330 core

out vec4 fragColor;

in vec2 st;
uniform sampler2D tex;
uniform float smoothness = 25.0;
uniform mat3 normalMatrix;

// Cálculo del gradiente mediante forward differences
void main()
{
    // Cálculo del gradiente en el punto st
    float epsilon = 1.0 / 128.0;

    // Cogemos las alturas de 3 puntos, 2 para eje x y 2 para eje y
    vec3 color = texture(tex, st).rgb;
    vec3 color_dx = texture(tex, st + vec2(epsilon, 0)).rgb;
    vec3 color_dy = texture(tex, st + vec2(0, epsilon)).rgb;

    // El color rojo de la textura representa la altura del punto, calculamos la pendiente restando las dos alturas
    float Gx = (color_dx.r - color.r) / epsilon;
    float Gy = (color_dy.r - color.r) / epsilon;

    // Terminamos de añadir la iluminación con la nueva normal calculada a partir de las alturas
    vec3 normal = normalize(vec3(-Gx, -Gy, smoothness));
    vec3 N = normalize(normalMatrix * normal);
    fragColor = vec4(N.z);
}
