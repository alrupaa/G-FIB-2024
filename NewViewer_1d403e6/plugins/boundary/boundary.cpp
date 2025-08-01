#include "boundary.h"
#include "glwidget.h"
#include <set>
#include <map>
using namespace std;

void Boundary::printInfo() 
{
	Scene* scn = scene();
	int numObjects = scn->objects().size();
	
	for (int i = 0; i < numObjects; ++i) {
		cout << "Information for object " << i << ":" << endl;

		const Object& obj = scn->objects()[i];	// Accedemos al objeto i
		
		// Calcular el número de aristas sin repeticiones y aristas frontera
		set<pair<int, int>> uniqueEdges;
		map<pair<int, int>, int> edgeCount;
		for (const Face& face : obj.faces()) {
			int numVerticesInFace = face.numVertices();
			for (int j = 0; j < numVerticesInFace; ++j) {
				int v1 = face.vertexIndex(j);
				int v2 = face.vertexIndex((j + 1) % numVerticesInFace);
				if (v1 > v2) std::swap(v1, v2); // Asegurarse de que (v1, v2) siempre tenga el mismo orden

				// Insertar la arista en el conjunto de aristas únicas
				uniqueEdges.insert({v1, v2});

				// Incrementar el contador de aristas en el mapa
				if (edgeCount.find({v1, v2}) == edgeCount.end()) {
					edgeCount[{v1, v2}] = 1; // Si no existe, inicializar a 1
				} else {
					edgeCount[{v1, v2}]++; // Si existe, incrementar en 1
				}
			}
		}
		cout << "E: " << uniqueEdges.size() << endl;

		// Contar cuántos pares de aristas aparecen solo una vez
		int singleEdgeCount = 0;
		for (const auto& edge : edgeCount) {
			if (edge.second == 1) {
				++singleEdgeCount;
			}
		}
		cout << "Border: " << singleEdgeCount << endl;
	}
}

void Boundary::onPluginLoad()
{
	printInfo();
}

void Boundary::onObjectAdd()
{
	printInfo();
}
