#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 eyeCoord;

void main()
{
    vec3 vectorX = dFdx(eyeCoord);	// derivada respecto a X (coge el pixel del lado para poder calcularla)
    vec3 vectorY = dFdy(eyeCoord);	// derivada respecto a Y

    vec3 N = normalize(cross(vectorX, vectorY));	// Producto vectorial, obtengo la normal al plano formado por vectorX y vectorY

    fragColor = frontColor * N.z;
}
