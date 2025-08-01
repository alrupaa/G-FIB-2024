#include "skyplane.h"
#include "glwidget.h"

void Skyplane::onPluginLoad()
{
	GLWidget &g = *glwidget();
	g.makeCurrent();

	// Compilamos los shaders del cielo
	vs1 = new QOpenGLShader(QOpenGLShader::Vertex, this);
	vs1->compileSourceFile(g.getPluginPath() + "/../skyplane/sky.vert");
	fs1 = new QOpenGLShader(QOpenGLShader::Fragment, this);
	fs1->compileSourceFile(g.getPluginPath() + "/../skyplane/sky.frag");
	sky = new QOpenGLShaderProgram(this);
	sky->addShader(vs1);
	sky->addShader(fs1);
	sky->link();

	// Compilamos los shaders del espejo
	vs2 = new QOpenGLShader(QOpenGLShader::Vertex, this);
	vs2->compileSourceFile(g.getPluginPath() + "/../skyplane/mirror.vert");
	fs2 = new QOpenGLShader(QOpenGLShader::Fragment, this);
	fs2->compileSourceFile(g.getPluginPath() + "/../skyplane/mirror.frag");
	mirror = new QOpenGLShaderProgram(this);
	mirror->addShader(vs2);
	mirror->addShader(fs2);
	mirror->link();

	// Cargamos la textura del cielo
	QString filename = QFileDialog::getOpenFileName(0, "Open Image", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img0(filename);	
	QImage im0 = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
    g.makeCurrent();
	g.glActiveTexture(GL_TEXTURE0);
	g.glGenTextures( 1, &textureId0);
	g.glBindTexture(GL_TEXTURE_2D, textureId0);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im0.width(), im0.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im0.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);
}

void Skyplane::drawRectangulo() {
	GLWidget &g = *glwidget();
	g.makeCurrent();

	// 1. Create VBO Buffers en caso de que no existan
	if (!created)
	{
		created = true;

		// Create & bind empty VAO
		g.glGenVertexArrays(1, &VAO_rect);
		g.glBindVertexArray(VAO_rect);

		// Create VBO con coordenadas de clip space
		float coords[] = { -1, -1, 0.9,  // Bottom-left corner
							1, -1, 0.9,  // Bottom-right corner
						   -1,  1, 0.9,  // Top-left corner
							1,  1, 0.9}; // Top-right corner

		GLuint VBO_coords;
		g.glGenBuffers(1, &VBO_coords);
		g.glBindBuffer(GL_ARRAY_BUFFER, VBO_coords);
		g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_STATIC_DRAW);
		g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
		g.glEnableVertexAttribArray(0);
		g.glBindVertexArray(0);
	}

	// 2. Draw
	g.glBindVertexArray(VAO_rect);
	g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	g.glBindVertexArray(0);
}


bool Skyplane::paintGL()
{
	GLWidget &g = *glwidget();
	g.makeCurrent();
	
	// 1. Pintar rectángulo texturado usando los shaders del cielo
	// activo el shader del cielo y le paso todos los parámetros necesarios
	sky->bind();
	g.glBindTexture(GL_TEXTURE_2D, textureId0);
	sky->setUniformValue("sampler0", 0);
	sky->setUniformValue("modelViewProjectionMatrix", g.camera()->projectionMatrix() * g.camera()->viewMatrix());
	sky->setUniformValue("modelViewMatrix", g.camera()->viewMatrix());
	drawRectangulo();
	sky->release();
	
	// 2. Pintar la escena usando los shaders del 
	mirror->bind();
	mirror->setUniformValue("sampler0", 0);
	mirror->setUniformValue("modelViewProjectionMatrix", g.camera()->projectionMatrix() * g.camera()->viewMatrix());
	mirror->setUniformValue("modelViewMatrix", g.camera()->viewMatrix());
	if (drawPlugin()) drawPlugin()->drawScene();
	mirror->release();

	// Desactivamos todo
	g.glBindTexture(GL_TEXTURE_2D, 0);
	g.defaultProgram()->bind();

	return true;
}
