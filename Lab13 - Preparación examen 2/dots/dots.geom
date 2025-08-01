#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;

uniform mat4 modelViewProjectionMatrix;
uniform bool culling;

in vec3 N[];
in vec4 vfrontColor[];
in vec3 vP[]; // posición original del vértice en object space

out vec4 gfrontColor;
out vec3 P;
out vec3 C;

void main()
{
    // Culling por backface
    if (culling) {
        bool cull = true;
        for (int i = 0; i < 3; i++) {
            if (N[i].z > 0.0) {
                cull = false;
                break;
            }
        }
        if (cull) return;
    }

    // Centro en object space
    C = (vP[0] + vP[1] + vP[2]) / 3.0;

    for (int i = 0; i < 3; ++i) {
        gfrontColor = vfrontColor[i];
        P = vP[i];
        gl_Position = modelViewProjectionMatrix * vec4(vP[i], 1.0);
        EmitVertex();
    }
    EndPrimitive();
}