#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float time;

// Rotación del cuerpo de rodillas hacia arriba en eje x
void main()
{
    vec4 TransformedVertex = vec4(vertex, 1.0); // Para desplazar necesito un vec4
    if (vertex.y >= 0.5) {  // Solo roto los vértices de arriba

        // Desplazo el vértice hacia el origen para hacer la rotación
        // 1 0 0 0
        // 0 1 0 -1
        // 0 0 1 0
        // 0 0 0 1
        // Resto 1 porque en el centro del cuerpo se encuentra 1.0 en y
        mat4 desp = mat4(   // Por columnas
            vec4(1.0, 0.0, 0.0, 0.0),
            vec4(0.0, 1.0, 0.0, 0.0),
            vec4(0.0, 0.0, 1.0, 0.0),
            vec4(0.0, -1.0, 0.0, 1.0)   // Desplazo 1 unidad en y porque si la rodilla se encuentra a 0.5 si quiero llevar el centro al origen debo restar 1. La rodilla es como 1/4 del cuerpo
        );

        // Calculo el ángulo de rotación en el otro sentido
        float angle = (TransformedVertex.y - 0.5) * sin(time);
        mat4 rot = mat4(
            vec4(1.0, 0.0, 0.0, 0.0),
            vec4(0.0, cos(angle), sin(angle), 0.0),
            vec4(0.0, -sin(angle), cos(angle), 0.0),
            vec4(0.0, 0.0, 0.0, 1.0)
        );
        
        // Vuelvo a desplazar el vértice a su posición original
        mat4 despInv = mat4(
            vec4(1.0, 0.0, 0.0, 0.0),
            vec4(0.0, 1.0, 0.0, 0.0),
            vec4(0.0, 0.0, 1.0, 0.0),
            vec4(0.0, 1.0, 0.0, 1.0)
        );

        // Aplico las transform
        TransformedVertex = despInv * rot * desp * TransformedVertex;
    }

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0);
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * TransformedVertex;
}
