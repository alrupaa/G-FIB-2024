#include "resaltatObjecteSeleccionat.h"
#include "glwidget.h"

/*
	Hay que entender que este plugin no se usa para dibujar la escena,
	el propio viewer dibuja toda la escena con sus shaders por defecto y
	luego ejecuta el postFrame que yo he implementado para dibujar la bounding box
	del objeto seleccionado.
*/

void ResaltatObjecteSeleccionat::onPluginLoad()
{
	// Carregar shader, compile & link 
	vs=new QOpenGLShader(QOpenGLShader::Vertex, this);
	vs->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/resaltatObjecteSeleccionat/boundingBox.vert");
	fs=new QOpenGLShader(QOpenGLShader::Fragment, this);
	fs->compileSourceFile("/home/alejandro/Documentos/G/NewViewer_1d403e6/plugins/resaltatObjecteSeleccionat/boundingBox.frag");
	program=new QOpenGLShaderProgram(this);
	program->addShader(vs);
	program->addShader(fs);
	program->link();
	cajaCreada=false;	// Al inicio no se ha creado el VAO de la bounding box
}

void ResaltatObjecteSeleccionat::createVAOBoundingBox() {
	GLWidget &g = *glwidget();
	g.makeCurrent();
	g.glGenVertexArrays(1, &boundingBoxVAO);
	g.glBindVertexArray(boundingBoxVAO);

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

	g.glGenBuffers(1, &boundingBoxVertexVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, boundingBoxVertexVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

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
	
	g.glGenBuffers(1, &boundingBoxColorVBO);
	g.glBindBuffer(GL_ARRAY_BUFFER, boundingBoxColorVBO);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
	g.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(1);

	g.glBindVertexArray(0);
}
  

void ResaltatObjecteSeleccionat::pintarCaja()
{
	// scene()->selectedObject() devuelve el índice al objeto seleccionado
	int selected = (int)scene()->objects().size() - 1;	// Selecciono el último objeto para debuggear
	if (selected >= 0 and selected < (int)scene()->objects().size()) {
		
		if (!cajaCreada) {	// Si es la primera vez que selecciono creo la bounding box normalizada
			createVAOBoundingBox();
			cajaCreada=true;
		}

		// Ahora establezco los uniforms para pintar la bounding box
		QMatrix4x4 MVP= camera()->projectionMatrix() * camera()->viewMatrix();
    	program->setUniformValue("modelViewProjectionMatrix", MVP);

		const Object &obj = scene()->objects()[selected];
    	program->setUniformValue("boundingBoxMin",obj.boundingBox().min());
    	program->setUniformValue("boundingBoxMax",obj.boundingBox().max());
		
		GLWidget &g = *glwidget();
		g.makeCurrent();
		g.glBindVertexArray(boundingBoxVAO);
		g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // activar pintar nomes linies
		g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 36);
		g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // desactivar
		g.glBindVertexArray(0);
	}
}

void ResaltatObjecteSeleccionat::postFrame()
{
	program->bind();
	pintarCaja();
	program->release();
}
