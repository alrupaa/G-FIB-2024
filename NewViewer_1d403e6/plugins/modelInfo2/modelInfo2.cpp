#include "modelInfo2.h"
#include "glwidget.h"

// Ahora imprimiremos todos los datos en el viewport en vez de por terminal por lo que habrá que guardarlos en variables
void ModelInfo2::updateModelInfo()
{
	Scene* scn = scene();
	numObjects = scn->objects().size();
	numPolygons = 0;
	numTriangles = 0;
	numVertices = 0;
	
	for (int i = 0; i < numObjects; ++i) {
		const Object& obj = scn->objects()[i];	// Accedemos al objeto i
		
		int numFaces = obj.faces().size();	// Número de caras del objeto

		numPolygons += numFaces;	// Actualizamos el número de polígonos
		
		for (int j = 0; j < numFaces; ++j) {
			const Face& face = obj.faces()[j];	// Accedemos a la cara j del objeto i
			numVertices += face.numVertices();	// Actualizamos el número de vértices
			
			if (face.numVertices() == 3) {	// Si la cara tiene 3 vértices, es un triángulo
				numTriangles++;
			}
		}
	}
}

void ModelInfo2::postFrame()
{
	painter.begin(glwidget());
	QFont font;
	font.setPixelSize(15);
	painter.setFont(font);

	int x = 10;
	int y = 20;

	painter.drawText(x, y, QString("Number of objects: %1").arg(numObjects));
	painter.drawText(x, y + 20, QString("Number of polygons: %1").arg(numPolygons));
	painter.drawText(x, y + 40, QString("Number of triangles: %1").arg(numTriangles));
	painter.drawText(x, y + 60, QString("Number of vertices: %1").arg(numVertices));
	if (numPolygons != 0) painter.drawText(x, y + 80, QString("Percentage of triangles: %1%").arg(double(numTriangles / numPolygons) * 100));
	else painter.drawText(x, y + 80, QString("No triangles found"));
	painter.end();
}

void ModelInfo2::onPluginLoad()
{
	updateModelInfo();
}

void ModelInfo2::onObjectAdd()
{
	updateModelInfo();
}

void ModelInfo2::onObjectLoad()
{
	updateModelInfo();
}

void ModelInfo2::onSceneClear()
{
	updateModelInfo();
}