#ifndef _WIRE_H
#define _WIRE_H

#include "plugin.h" 
#include <QOpenGLShaderProgram>
#include <QOpenGLShader>

class Wire: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 bool paintGL();

  private:
	 QOpenGLShaderProgram *program;
	 QOpenGLShader *vs, *fs;
};

#endif
