#include "wire.h"
#include "glwidget.h"

void Wire::onPluginLoad()
{
	QString vs_src =
    "#version 330 core\n"
    "layout (location = 0) in vec3 vertex;"
    "layout (location = 1) in vec3 normal;"
    "out vec4 frontColor;"
    "out vec2 vtexCoord;"
	"uniform int isWire; "
    "uniform mat4 modelViewProjectionMatrix;"
    "uniform mat3 normalMatrix;"
    "void main() {"
    "   vec3 N = normalize(normalMatrix * normal);"
    "   frontColor = vec4(vec3(N.z),1.0) * isWire;"
    "   gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);"
    "}";
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceCode(vs_src);
    cout << "VS log:" << vs->log().toStdString() << endl;

    QString fs_src =
    "#version 330 core\n"
    "in vec4 frontColor;"
    "out vec4 fragColor;"
    "void main() {"
    "    fragColor = frontColor;"
    "}";
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceCode(fs_src);
    cout << "FS log:" << fs->log().toStdString() << endl;

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
    cout << "Link log:" << program->log().toStdString() << endl;
    	
}

bool Wire::paintGL()
{
	GLWidget & g = *glwidget();
	g.makeCurrent();

	// Paso 1: Imprimir la escena con VS+FS definidos
	program->bind();
	program->setUniformValue("modelViewProjectionMatrix", g.camera()->projectionMatrix() * g.camera()->viewMatrix());
	QMatrix3x3 normalMatrix = g.camera()->viewMatrix().normalMatrix();
	program->setUniformValue("normalMatrix", normalMatrix);
	program->setUniformValue("isWire", 1); // No es modo wireframe
	if (drawPlugin()) drawPlugin()->drawScene();

	// Paso 2: Volver a dibujar la escena con el mismo shader pero con un uniform adicional para que el color del fragmento sea negro
	program->setUniformValue("isWire", 0); // Modo wireframe
	// Dibujo los contornos de los objetos
	g.glEnable(GL_POLYGON_OFFSET_LINE); // Habilitar el desplazamiento de polígonos para líneas
	g.glPolygonOffset(-1.0f, -1.0f);    // Configurar el desplazamiento para dar prioridad a los contornos
	g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Dibujar solo las líneas
	if (drawPlugin()) drawPlugin()->drawScene();
	g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Restaurar el modo de dibujo a relleno
	g.glDisable(GL_POLYGON_OFFSET_LINE); // Deshabilitar el desplazamiento de polígonos

	program->release();

	return true;
}
