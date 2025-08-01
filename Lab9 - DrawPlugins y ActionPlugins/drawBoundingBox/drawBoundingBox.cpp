#include "drawBoundingBox.h"
#include "glwidget.h"

void DrawBoundingBox::onPluginLoad()
{
	// Creamos los shaders para poder imprimir la caja contenedora
	QString vs_src = 
	"#version 330 core\n"
	"layout(location = 0) in vec3 vertex;"
	"layout(location = 1) in vec3 color;"
	"uniform mat4 modelViewProjectionMatrix;"
	"uniform vec3 boundingBoxMin;"
	"uniform vec3 boundingBoxMax;"
	"out vec4 vColor;"
	"void main() {"
	"  vColor = vec4(color, 1.0);"
	"  vec3 scaleVec = boundingBoxMax - boundingBoxMin;"	// Caja contenedora real
	"  vec3 pos = boundingBoxMin + vertex * scaleVec;"		// Multiplica el vértice de la caja contenedora normalizada por el escalado y lo traslada + boundingBoxMin
	"  gl_Position = modelViewProjectionMatrix * vec4(pos, 1.0);"			// Como la caja normalizada va de 0 a 1 si le sumo la escala al boundingBoxMin tengo la posición exacta
	"}";
	vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
	vs->compileSourceCode(vs_src);
	cout << "VS log: " << vs -> log().toStdString() << endl;

	QString fs_src =
	"#version 330 core\n"
	"in vec4 vColor;"
	"out vec4 FragColor;"
	"void main() {"
	"  FragColor = vColor;"
	"}";
	fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
	fs->compileSourceCode(fs_src);
	cout << "FS log: " << fs -> log().toStdString() << endl;

	// Link shaders
	program = new QOpenGLShaderProgram(this);
	program->addShader(vs);
	program->addShader(fs);
	program->link();
	cout << "Program log: " << program->log().toStdString() << endl;


	// Create the bounding box VAO
	GLWidget &g = *glwidget();
	g.makeCurrent();
	g.glGenVertexArrays(1, &boundingBoxVAO);
	g.glBindVertexArray(boundingBoxVAO);
	// Create the VBOs
	// Vertices
	GLfloat vertices[] = {	// Truco poner todo X v Y v Z a (0,1) para fijar una cara, Ej, cara inferior Y = 0 siempre
		// Cara izquierda
		0,0,0,
		0,0,1,
		0,1,0,

		0,0,1,
		0,1,0,
		0,1,1,
		// Cara derecha
		1,0,0,
		1,0,1,
		1,1,0,
		
		1,0,1,
		1,1,0,
		1,1,1,
		// Cara inferior
		0,0,0,
		0,0,1,
		1,0,0,
		
		0,0,1,
		1,0,0,
		1,0,1,
		// Cara superior
		0,1,0,
		0,1,1,
		1,1,0,
		
		0,1,1,
		1,1,0,
		1,1,1,
		// Cara frontal
		0,0,0,
		0,1,0,
		1,0,0,
		
		0,1,0,
		1,0,0,
		1,1,0,
		// Cara trasera
		0,0,1,
		0,1,1,
		1,0,1,
		
		0,1,1,
		1,0,1,
		1,1,1
	};

	g.glGenBuffers(1, &vertexVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, vertexVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

	// Colors
	GLfloat colors[] = {
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0,
		1,0,0
	};

	g.glGenBuffers(1, &colorVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
	g.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(1);
	
	// Desactivamos el VAO
	g.glBindVertexArray(0);
}

// Pasamos uniforms y pintamos la caja contenedora de cada objeto
void DrawBoundingBox::postFrame()
{
	program->bind();
	program->setUniformValue("modelViewProjectionMatrix", camera()->projectionMatrix() * camera()->viewMatrix());

	GLWidget &g = *glwidget();
	g.makeCurrent();

	Scene *scn = scene();
	const vector<Object> &objects = scn->objects();
	int size  = objects.size();
	for (int i = 0; i < size; ++i) {
        // pintar la capsa contenidora de tots els objectes de l'escena
        program->setUniformValue("boundingBoxMin", objects[i].boundingBox().min());
        program->setUniformValue("boundingBoxMax", objects[i].boundingBox().max());
        g.glBindVertexArray(boundingBoxVAO);
        g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // activar pintar nomes linies
        g.glDrawArrays(GL_TRIANGLES, 0, 36);
        g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // desactivar
        g.glBindVertexArray(0);
    }

	program->release();
}
