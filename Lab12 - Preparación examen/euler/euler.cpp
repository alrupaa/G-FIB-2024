#include "euler.h"
#include "glwidget.h"
#include <set>


void Euler::printInfo()
{
	Scene* scn = scene();
	int numObjects = scn->objects().size();
	
	for (int i = 0; i < numObjects; ++i) {
		cout << "Information for object " << i << ":" << endl;

		const Object& obj = scn->objects()[i];	// Accedemos al objeto i
		
		int numFaces = obj.faces().size();	// Número de caras del objeto
		cout << "F: " << numFaces << endl;
		
		int numVertices = obj.vertices().size();	// Número de vértices del objeto
		cout << "V: " << numVertices << endl;

		// Calcular el número de aristas sin repeticiones
		std::set<std::pair<int, int>> uniqueEdges;
		for (const Face& face : obj.faces()) {
			int numVerticesInFace = face.numVertices();
			for (int j = 0; j < numVerticesInFace; ++j) {
				int v1 = face.vertexIndex(j);
				int v2 = face.vertexIndex((j + 1) % numVerticesInFace);
				if (v1 > v2) std::swap(v1, v2); // Asegurarse de que (v1, v2) siempre tenga el mismo orden
				uniqueEdges.insert({v1, v2});
			}
		}
		cout << "E: " << uniqueEdges.size() << endl;

		// Calcular la característica de Euler X = F + V - E
		int eulerCharacteristic = numFaces + numVertices - uniqueEdges.size();
		cout << "X: " << eulerCharacteristic << endl;
		cout << endl;
	}
}

void Euler::onPluginLoad()
{
	printInfo();
}

void Euler::onObjectAdd()
{
	printInfo();
}
