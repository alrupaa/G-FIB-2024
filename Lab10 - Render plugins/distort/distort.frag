#version 330 core
out vec4 fragColor;

uniform sampler2D colorMap;

uniform float SIZE;
uniform float time;

const int W = 4; // filter size: 2W*2W

void main()
{
    vec2 st = (gl_FragCoord.xy - vec2(0.5)) / SIZE; // obtiene st normalizando el pixel actual
    vec2 newST = st  + vec2(0.01*sin(10*time + 30*st.x)); // aplica la distorsión
    fragColor = texture(colorMap, newST);
}

