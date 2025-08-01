#include "myEffect.h"
#include "glwidget.h"

void MyEffect::onPluginLoad()
{
	cout << "Load!" << endl;
}

void MyEffect::preFrame()
{
	//glDisable(GL_DEPTH_TEST);	// Desactiva el test de profundidad

	//glEnable(GL_DEPTH_TEST);	// Activa el test de profundidad
	//glDepthMask(GL_FALSE);	// Desactiva la escritura en el buffer de profundidad por lo que malos resultados

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);		// Las caras traseras no se dibujan
}

void MyEffect::postFrame()
{
	
}

void MyEffect::onObjectAdd()
{
	cout << "Object added!" << scene()->objects().size() << endl;	// Número de objetos en la escena
}

bool MyEffect::drawScene()
{
	return false; // return true only if implemented
}

bool MyEffect::drawObject(int)
{
	return false; // return true only if implemented
}

bool MyEffect::paintGL()
{
	return false; // return true only if implemented
}

void MyEffect::keyPressEvent(QKeyEvent *)
{
	
}

void MyEffect::mouseMoveEvent(QMouseEvent *)
{
	
}

