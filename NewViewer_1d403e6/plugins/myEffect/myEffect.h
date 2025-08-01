#ifndef _MYEFFECT_H
#define _MYEFFECT_H

#include "plugin.h" 

class MyEffect: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();	// Se llama cada vez que se carga el plugin
	 void preFrame();		// Se llama antes de dibujar la escena	 (útil para cargar shaders propios)
	 void postFrame();		// Se llama después de dibujar la escena (útil para pintar más cosas)

	 void onObjectAdd();	// Se llama cada vez que se añade un objeto a la escena   
	 bool drawScene();		// Se llama para dibujar la escena
	 bool drawObject(int);	// Se llama para dibujar un objeto de la escena

	 bool paintGL();

	 void keyPressEvent(QKeyEvent *);
	 void mouseMoveEvent(QMouseEvent *);
  private:
	// add private methods and attributes here
};

#endif
