#ifndef _SKYPLANE_H
#define _SKYPLANE_H

#include "plugin.h" 
#include <QOpenGLShaderProgram>
#include <QOpenGLShader>

class Skyplane: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 bool paintGL();

  private:
	void drawRectangulo();
	QOpenGLShaderProgram *sky, *mirror;
	QOpenGLShader *vs1, *vs2;
	QOpenGLShader *fs1, *fs2;  

	GLuint VAO_rect;
	bool created = false;
	GLuint textureId0;
};

#endif
