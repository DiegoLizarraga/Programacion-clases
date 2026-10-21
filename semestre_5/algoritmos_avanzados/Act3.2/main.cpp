/*
 * Actividad 3.2 - Implementación del coloreo de grafos.
 * main.cpp: lee de la entrada estándar un grafo no dirigido en forma de matriz de
 * adyacencia (primero el número de nodos n y luego n renglones de n valores) y le asigna
 * un color a cada nodo con el algoritmo greedy de la presentación 20: cada nodo, en
 * orden, recibe el color de número más bajo que no tenga ninguno de sus vecinos. Si no
 * es posible colorear el grafo (un nodo adyacente a sí mismo, o una entrada sin grafo
 * completo), imprime "It is not possible to assign colors to nodes".
 * En las complejidades, n es el número de nodos.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 20/10/2026
 */

/*
 * Casos de prueba: las entradas están en tests/inputs y la salida esperada en
 * tests/expected; se corren todos con bash run_tests.sh. Los resultados se calcularon a
 * mano.
 *
 * Funcionalidad 1: sí es posible asignar colores (colores de los nodos 0, 1, 2, ...).
 * 1. caso01_ejemplo.txt: el ejemplo de la actividad (5 nodos) -> 0, 0, 1, 2, 1.
 * 2. caso02_un_nodo.txt: caso extremo, un solo nodo -> 0.
 * 3. caso03_sin_aristas.txt: caso extremo, 5 nodos sin aristas -> 0, 0, 0, 0, 0.
 * 4. caso04_completo.txt: caso extremo, grafo completo de 4 nodos -> 0, 1, 2, 3.
 *
 * Funcionalidad 2: no es posible asignar colores (imprime NOT_POSSIBLE_MESSAGE).
 * 5. caso05_lazo_un_nodo.txt: un solo nodo adyacente a sí mismo.
 * 6. caso06_lazo_en_grafo.txt: grafo de 4 nodos donde el nodo 2 es adyacente a sí mismo.
 * 7. caso07_sin_nodos.txt: caso extremo, n = 0 (no hay nodos que colorear).
 * 8. caso08_matriz_incompleta.txt: n = 3, pero solo vienen 2 renglones de la matriz.
 */

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/* Mensaje que se imprime cuando no se le pueden asignar colores a los nodos. */
const std::string NOT_POSSIBLE_MESSAGE = "It is not possible to assign colors to nodes";

/*
 * Lee la matriz de adyacencia de la entrada estándar: primero el número de nodos y
 * después sus n x n valores (0 = no hay arista, cualquier otro valor = hay arista).
 * @param adjacency aquí se guarda la matriz leída
 * @return true si se leyó un grafo con al menos un nodo y su matriz completa
 * Complejidad: O(n^2) en tiempo y espacio.
 */
bool readAdjacencyMatrix(std::vector<std::vector<int>> &adjacency) {
	int nodeCount = 0;
	bool validInput = false;
	if (std::cin >> nodeCount && nodeCount > 0) {
		std::size_t size = static_cast<std::size_t>(nodeCount);
		adjacency.assign(size, std::vector<int>(size, 0));
		validInput = true;
		for (std::size_t row = 0; row < size; row++) {
			for (std::size_t column = 0; column < size; column++) {
				validInput = validInput && std::cin >> adjacency[row][column];
			}
		}
	}
	return validInput;
}

/*
 * Revisa si algún nodo es adyacente a sí mismo (un 1 en la diagonal de la matriz). Ese
 * nodo tendría que tener un color distinto al suyo, así que el grafo no se puede colorear.
 * @param adjacency matriz de adyacencia
 * @return true si al menos un nodo tiene una arista hacia sí mismo
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
bool hasSelfLoop(const std::vector<std::vector<int>> &adjacency) {
	bool selfLoopFound = false;
	for (std::size_t node = 0; node < adjacency.size(); node++) {
		selfLoopFound = selfLoopFound || adjacency[node][node] != 0;
	}
	return selfLoopFound;
}

/*
 * Indica si dos nodos son adyacentes. Como el grafo es no dirigido, basta con que la
 * arista aparezca en cualquiera de los dos sentidos de la matriz.
 * @param adjacency matriz de adyacencia
 * @param first primer nodo
 * @param second segundo nodo
 * @return true si hay una arista entre los dos nodos
 * Complejidad: O(1) en tiempo y espacio.
 */
bool areAdjacent(const std::vector<std::vector<int>> &adjacency, std::size_t first, std::size_t second) {
	return adjacency[first][second] != 0 || adjacency[second][first] != 0;
}

/*
 * Busca el color de número más bajo que no usa ninguno de los vecinos del nodo que ya
 * tienen color (los nodos anteriores a él). Como esos vecinos son menos de node + 1,
 * siempre hay un color libre entre 0 y node.
 * @param adjacency matriz de adyacencia
 * @param color colores ya asignados a los nodos 0 a node - 1
 * @param node nodo que se va a colorear
 * @return el color más bajo que se le puede asignar al nodo
 * Complejidad: O(n) en tiempo y espacio.
 */
std::size_t findLowestFreeColor(const std::vector<std::vector<int>> &adjacency, const std::vector<std::size_t> &color, std::size_t node) {
	std::vector<bool> usedColor(node + 1, false);
	std::size_t freeColor = 0;
	for (std::size_t neighbor = 0; neighbor < node; neighbor++) {
		if (areAdjacent(adjacency, node, neighbor)) {
			usedColor[color[neighbor]] = true;
		}
	}
	while (usedColor[freeColor]) {
		freeColor++;
	}
	return freeColor;
}

/*
 * Algoritmo greedy de coloreo (presentación 20): el primer nodo recibe el color 0 y cada
 * uno de los demás, en orden, recibe el color de número más bajo que no tenga ninguno de
 * sus vecinos ya coloreados; si todos los colores usados están ocupados, recibe uno nuevo.
 * No siempre usa el mínimo de colores, pero nunca usa más de d + 1 (d = grado máximo).
 * @param adjacency matriz de adyacencia de un grafo sin lazos
 * @return color[i] = color asignado al nodo i
 * Complejidad: O(n^2) en tiempo (cada nodo revisa su renglón de la matriz y busca su
 * color libre en O(n)) y O(n) en espacio.
 */
std::vector<std::size_t> greedyColoring(const std::vector<std::vector<int>> &adjacency) {
	std::vector<std::size_t> color(adjacency.size(), 0);
	for (std::size_t node = 0; node < adjacency.size(); node++) {
		color[node] = findLowestFreeColor(adjacency, color, node);
	}
	return color;
}

/*
 * Imprime el color asignado a cada nodo, un nodo por línea.
 * @param color color[i] = color asignado al nodo i
 * @return nada (solo imprime)
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
void printColors(const std::vector<std::size_t> &color) {
	for (std::size_t node = 0; node < color.size(); node++) {
		std::cout << "Node: " << node << ", Assigned Color: " << color[node] << std::endl;
	}
}

/*
 * Lee el grafo, revisa si se puede colorear y, si se puede, imprime los colores que le
 * asigna el algoritmo greedy a cada nodo.
 * @return 0 al terminar
 * Complejidad: O(n^2) en tiempo y espacio.
 */
int main() {
	std::vector<std::vector<int>> adjacency = {};
	bool validInput = readAdjacencyMatrix(adjacency);
	if (!validInput || hasSelfLoop(adjacency)) {
		std::cout << NOT_POSSIBLE_MESSAGE << std::endl;
	} else {
		printColors(greedyColoring(adjacency));
	}
	return 0;
}
