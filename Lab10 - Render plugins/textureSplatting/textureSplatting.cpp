#include "textureSplatting.h"
#include "glwidget.h"

void TextureSplatting::onPluginLoad()
{
    GLWidget &g = *glwidget();
    g.makeCurrent();
	// VS
    QString vs_src = 
		"#version 330 core\n"
		"layout (location = 0) in vec3 vertex;"
		"layout (location = 1) in vec3 normal;"
		"layout (location = 2) in vec3 color;"
		"layout (location = 3) in vec2 texCoord;"
		"out vec3 vNormal;"
		"out vec2 vtexCoord;"
		"uniform mat4 modelViewProjectionMatrix;"
		"uniform mat3 normalMatrix;"
		"void main()"
		"{"
		"	vec3 N = normalize(normalMatrix * normal);"
		"	vNormal = N;"
		"	vtexCoord = texCoord;"
		"	gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);"
		"}";

    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceCode(vs_src);

	// FS
    QString fs_src =
		"#version 330 core\n"
		"in vec3 vNormal;"
		"in vec2 vtexCoord;"
		"out vec4 fragColor;"
		"uniform sampler2D noise0;"
		"uniform sampler2D rock1;"
		"uniform sampler2D grass2;"
		"void main()"
		"{"
		"	float r = texture(noise0, vtexCoord).r;"
		"	fragColor = mix(texture(rock1, vtexCoord), texture(grass2, vtexCoord), r) * vNormal.z;"
		"}";
	
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceCode(fs_src);

	// Program  
  	program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
	program->addShader(fs);
	program->link();

    // PARA CARGAR TEXTURAS
	// Load Texture 1
	QString filename = QFileDialog::getOpenFileName(0, "Open Image", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img0(filename);	
	QImage im0 = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
    g.makeCurrent();

	g.glActiveTexture(GL_TEXTURE0);     // Activo la textura 0 declarada en el .h
	g.glGenTextures( 1, &textureId0);   // Genero la textura 0
	g.glBindTexture(GL_TEXTURE_2D, textureId0); // La activo
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im0.width(), im0.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im0.bits()); // Le paso la imagen
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);  // Desactivo la textura 0

	// Load Texture 2
	QString filename2 = QFileDialog::getOpenFileName(0, "Open Image 2", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img1(filename2);	
	QImage im1 = img1.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
    g.makeCurrent();

	g.glActiveTexture(GL_TEXTURE1);
	g.glGenTextures( 1, &textureId1);
	g.glBindTexture(GL_TEXTURE_2D, textureId1);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im1.width(), im1.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im1.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);

	// Load Texture 3
	QString filename3 = QFileDialog::getOpenFileName(0, "Open Image 3", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img2(filename3);	
	QImage im2 = img2.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
	g.makeCurrent();

	g.glActiveTexture(GL_TEXTURE2);
	g.glGenTextures( 1, &textureId2);
	g.glBindTexture(GL_TEXTURE_2D, textureId2);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im2.width(), im2.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im2.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureSplatting::preFrame()
{
    GLWidget &g = *glwidget();
    g.makeCurrent();

    // bind shader and define uniforms
    program->bind();
    program->setUniformValue("noise0", 0);  // texture unit del primer sampler 
    program->setUniformValue("rock1", 1);  	// texture unit del segon  sampler 
	program->setUniformValue("grass2", 2);  // texture unit del segon  sampler 
    program->setUniformValue("modelViewProjectionMatrix", g.camera()->projectionMatrix() * g.camera()->viewMatrix());
	program->setUniformValue("normalMatrix", g.camera()->viewMatrix().normalMatrix()); // Matriz normal para el shader
    
    // bind textures
    g.glActiveTexture(GL_TEXTURE0);
    g.glBindTexture(GL_TEXTURE_2D, textureId0); // En la textura 0 está la imagen guardada en textureId0
    g.glActiveTexture(GL_TEXTURE1);
    g.glBindTexture(GL_TEXTURE_2D, textureId1); // En la textura 1 está la imagen guardada en textureId1
	g.glActiveTexture(GL_TEXTURE2);
    g.glBindTexture(GL_TEXTURE_2D, textureId2); // En la textura 1 está la imagen guardada en textureId1
}

void TextureSplatting::postFrame()
{
    GLWidget &g = *glwidget();
    g.makeCurrent();

    // bind default shaders
    g.defaultProgram()->bind(); // Vinculamos el shader por defecto para que no se vea afectada la escena   

    // unbind textures
    g.glActiveTexture(GL_TEXTURE0);     // Al terminar de pintar desvinculamos las texturas de los shaders
    g.glBindTexture(GL_TEXTURE_2D, 0);
    g.glActiveTexture(GL_TEXTURE1);
    g.glBindTexture(GL_TEXTURE_2D, 0);
	g.glActiveTexture(GL_TEXTURE2);
    g.glBindTexture(GL_TEXTURE_2D, 0);
}
