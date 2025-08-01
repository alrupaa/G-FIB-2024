#include "showDegree.h"
#include "glwidget.h"

// Calcula el grado medio de los vértices de la escena
void ShowDegree::onPluginLoad()
{
	const Object &obj = scene()->objects()[0];	// Cojo el único objeto de la escena
	const int numCaras = obj.faces().size();
	const int numVertexCaras = numCaras * 3;	// Cada cara tiene 3 vértices
	const int numVertex = obj.vertices().size();
	mediaGrado = double(numVertexCaras) / double(numVertex);	// Media de grados de los vértices = numero de vértices repetidos / numero de vértices
}

// Imprime el resultado en el propio viewport
void ShowDegree::postFrame()
{
	painter.begin(glwidget());
	QFont font;
	font.setPixelSize(20);
	painter.setFont(font);
	painter.drawText(10, 20, QString("Grado medio de los vértices: %1").arg(mediaGrado));
	painter.end();
}
