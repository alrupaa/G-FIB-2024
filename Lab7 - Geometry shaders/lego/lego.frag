#version 330 core

in vec4 gfrontColor;
out vec4 fragColor;

in float topFace;
in vec2 gtexCoord;

uniform sampler2D lego;

// No termina de verse bien los legos
void main()
{
    vec4 texColor = texture(lego, gtexCoord);
    texColor *= 0.5;
    if (topFace > 0.0) fragColor = gfrontColor - texColor;
    else fragColor = gfrontColor;
}
