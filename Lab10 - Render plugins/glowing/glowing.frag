#version 330 core
out vec4 fragColor;

uniform sampler2D colorMap;

uniform float SIZE;

const int W = 4; // filter size: 2W*2W

void main()
{
    vec2 st = (gl_FragCoord.xy - vec2(0.5)) / SIZE; // obtiene st normalizando el pixel actual
    float a = 1.0/SIZE; // ancho de un texel

    vec4 sum=vec4(0.0);
    float count = 0.0;
    for (int i=-W; i<W; ++i)    // Se hace una especie de convolución para decidir el color del pixel
    for (int j=-W; j<W; ++j)
    {
        vec4 tmp = texture(colorMap, st+vec2(a*float(i), a*float(j)));
        if (length(tmp.rgb)>0.0) // assumes background is black 
        {
            float w = max(0.0, float(W) - length(vec2(float(i), float(j))));
            count += w;
            sum += w*tmp;
        } 
    }
    sum /= count;
    sum = pow(sum, vec4(5.0));
        
    fragColor = mix(texture2D(colorMap, st), sum, 0.8);
    
}

