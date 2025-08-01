#ifndef _MODELINFO2_H
#define _MODELINFO2_H

#include "plugin.h" 
#include <QPainter>

class ModelInfo2: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 void postFrame();

	 void onObjectAdd();
	 void onObjectLoad();
	 void onSceneClear();

  private:
	 void updateModelInfo();
	 int numObjects;
	 int numPolygons;
	 int numTriangles;
	 int numVertices;
	 QPainter painter;
};

#endif
