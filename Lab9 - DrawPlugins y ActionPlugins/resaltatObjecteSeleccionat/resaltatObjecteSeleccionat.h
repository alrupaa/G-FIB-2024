#ifndef _RESALTATOBJECTESELECCIONAT_H
#define _RESALTATOBJECTESELECCIONAT_H

#include "plugin.h" 
#include <QOpenGLShaderProgram>
#include <QOpenGLShader>
#include <glwidget.h>

class ResaltatObjecteSeleccionat: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	void onPluginLoad();
	void postFrame();

  private:
  	QOpenGLShaderProgram *program;
  	QOpenGLShader *vs;
  	QOpenGLShader *fs;

	bool cajaCreada;

	GLuint boundingBoxVAO;
	GLuint boundingBoxColorVBO;
	GLuint boundingBoxVertexVBO;

	void pintarCaja();
	void createVAOBoundingBox();
};

#endif
