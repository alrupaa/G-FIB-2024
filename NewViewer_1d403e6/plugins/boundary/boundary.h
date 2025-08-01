#ifndef _BOUNDARY_H
#define _BOUNDARY_H

#include "plugin.h" 

class Boundary: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 void onObjectAdd();

  private:
	 void printInfo();
};

#endif
