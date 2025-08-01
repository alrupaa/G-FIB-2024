#ifndef _MODELINFO1_H
#define _MODELINFO1_H

#include "plugin.h" 

class Modelinfo1: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 void onObjectAdd();
	 void onObjectLoad();
	 void onSceneClear();

  private:
	 void printModelInfo();
};

#endif
