#include "modelinfo1.h"
#include "glwidget.h"

void Modelinfo1::printModelInfo() {
	Scene* scn = scene();
	int numObjects = scn->objects().size();
	int numPolygons = 0;
	int numTriangles = 0;
	int numVertices = 0;

	// Por cada objeto de la escena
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

	// Imprimimos la información
	cout << "Model Information:" << endl;
	cout << "Number of objects: " << numObjects << endl;
	cout << "Number of polygons: " << numPolygons << endl;
	cout << "Number of triangles: " << numTriangles << endl;
	cout << "Number of vertices: " << numVertices << endl;
	if (numTriangles != 0) {
		cout << "Percentage of triangles: " << double(numTriangles/numPolygons) * 100 << "%" << endl;
	}
	else {
		cout << "No triangles found." << endl;
	}
}

// Usando solo estas funciones consigo que se muestre la información una única vez y no por cada frame
void Modelinfo1::onPluginLoad()
{
	printModelInfo();
}

void Modelinfo1::onObjectAdd()
{
	printModelInfo();
}

void Modelinfo1::onObjectLoad()
{
	printModelInfo();
}

void Modelinfo1::onSceneClear()
{
	printModelInfo();
}

