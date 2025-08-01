#version 330 core

in vec2 vtexCoord;
out vec4 fragColor;

uniform sampler2D explosion;
uniform sampler2D frameMap1;

uniform float time;

// Imagen original = 6x8
// 6 filas, 8 columnas
// 48 frames
void main() {
  float slice=1.0/30; //  30 fps
  int frame=int(mod(time/slice, 48)); // Qué frame es?
  int x=frame%8;    // Columna
  int y=5-frame/8;  // Fila (como el 0,0 es desde abajo a la izquierda desplazo 5 filas arriba)

  vec2 texCoord=vtexCoord*vec2(1.0/8, 1.0/6); // Divido en 8 columnas y 6 filas para quedarme solo con un frame y
  texCoord.x+=x/8.0;  // Desplazo en x
  texCoord.y+=y/6.0;  // Desplazo en y
  fragColor=texture(explosion, texCoord);
  fragColor*=fragColor.w; // Aplicamos la opacidad
}