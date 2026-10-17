/*
 * Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
 * main_MST.cpp: heurística del árbol de expansión mínima (MST-TSP). Lee una instancia en
 * formato TSPLIB de la entrada estándar (por ejemplo, ./main_MST < dsj1000.tsp), construye
 * el árbol de expansión mínima con Prim, visita sus ciudades en preorden (DFS) e imprime
 * el recorrido, su costo y el peso del árbol.
 * En las complejidades, n es el número de ciudades y L el tamaño de la entrada.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 16/10/2026
 */

#include <climits>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/* Ciudad de la instancia: su número en el archivo y sus coordenadas. */
struct City {
	int id = 0;
	double x = 0.0;
	double y = 0.0;
};

/*
 * Árbol de expansión mínima: padre (π) de cada ciudad, ciudades en el orden en que
 * entraron al árbol (order[0] es la raíz) y peso total del árbol. La raíz no tiene
 * padre (NIL en el pseudocódigo): su parent se queda en 0 y no se usa.
 */
struct SpanningTree {
	std::vector<std::size_t> parent = {};
	std::vector<std::size_t> order = {};
	long long weight = 0;
};

/*
 * Lee las ciudades de la entrada estándar. Se salta el encabezado del archivo hasta
 * NODE_COORD_SECTION y después lee líneas "id x y" hasta llegar a EOF.
 * @return las ciudades en el orden en que aparecen en el archivo
 * Complejidad: O(L) en tiempo y O(n) en espacio.
 */
std::vector<City> readCities() {
	std::vector<City> cities = {};
	std::string word = "";
	bool sectionFound = false;
	City city = City();
	while (!sectionFound && std::cin >> word) {
		sectionFound = word == "NODE_COORD_SECTION";
	}
	while (sectionFound && std::cin >> city.id >> city.x >> city.y) {
		cities.push_back(city);
	}
	return cities;
}

/*
 * Calcula la distancia entre dos ciudades con la regla CEIL_2D de dsj1000: la distancia
 * euclidiana redondeada hacia arriba.
 * @param first primera ciudad
 * @param second segunda ciudad
 * @return distancia entera entre las dos ciudades
 * Complejidad: O(1) en tiempo y espacio.
 */
long long computeDistance(const City &first, const City &second) {
	double deltaX = first.x - second.x;
	double deltaY = first.y - second.y;
	return static_cast<long long>(std::ceil(std::sqrt(deltaX * deltaX + deltaY * deltaY)));
}

/*
 * Calcula el costo de un recorrido cerrado: la suma de las distancias entre ciudades
 * consecutivas más el regreso de la última ciudad a la primera.
 * @param cities ciudades de la instancia
 * @param tour orden en que se visitan las ciudades (posiciones en cities)
 * @return costo total del recorrido
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
long long computeTourCost(const std::vector<City> &cities, const std::vector<std::size_t> &tour) {
	long long totalCost = 0;
	for (std::size_t position = 0; position < tour.size(); position++) {
		std::size_t nextPosition = (position + 1) % tour.size();
		totalCost += computeDistance(cities[tour[position]], cities[tour[nextPosition]]);
	}
	return totalCost;
}

/*
 * Imprime el nombre del algoritmo, el número de ciudades, el recorrido (con los números
 * de ciudad del archivo y regresando a la ciudad inicial) y su costo.
 * @param algorithmName nombre de la heurística
 * @param cities ciudades de la instancia
 * @param tour orden en que se visitan las ciudades
 * @param tourCost costo del recorrido
 * @return nada (solo imprime)
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
void printTour(const std::string &algorithmName, const std::vector<City> &cities, const std::vector<std::size_t> &tour, long long tourCost) {
	std::cout << "Algoritmo: " << algorithmName << std::endl;
	std::cout << "Ciudades: " << tour.size() << std::endl;
	std::cout << "Recorrido:";
	for (std::size_t position = 0; position < tour.size(); position++) {
		std::cout << " " << cities[tour[position]].id;
	}
	std::cout << " " << cities[tour[0]].id << std::endl;
	std::cout << "Costo: " << tourCost << std::endl;
}

/*
 * EXTRACT-MIN de Prim con la cola de prioridad guardada en un arreglo: saca de la cola la
 * ciudad fuera del árbol con la key menor (la marca como parte del árbol) y la
 * regresa. Si hay un empate, se queda con la que aparece primero en el archivo.
 * @param key key[v] es el peso de la arista más ligera que une a v con el árbol
 * @param inTree inTree[v] es true si v ya está en el árbol; aquí se marca la ciudad extraída
 * @return la ciudad extraída
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
std::size_t extractMin(const std::vector<long long> &key, std::vector<bool> &inTree) {
	std::size_t minimumCity = key.size();
	for (std::size_t city = 0; city < key.size(); city++) {
		if (!inTree[city] && (minimumCity == key.size() || key[city] < key[minimumCity])) {
			minimumCity = city;
		}
	}
	inTree[minimumCity] = true;
	return minimumCity;
}

/*
 * Algoritmo de Prim sobre el grafo completo, con la primera ciudad del archivo como raíz:
 * la raíz empieza con key = 0 y las demás con key = infinito. En cada paso entra al árbol
 * la ciudad con key mínima (EXTRACT-MIN) y se actualizan los valores key y los padres
 * de las ciudades que siguen fuera (DECREASE-KEY).
 * @param cities ciudades de la instancia (al menos una)
 * @return el árbol: padre de cada ciudad, orden en que entraron y peso total
 * Complejidad: O(n^2) en tiempo (n extracciones y n actualizaciones de O(n)) y O(n) en
 * espacio.
 */
SpanningTree primMinimumSpanningTree(const std::vector<City> &cities) {
	SpanningTree tree = SpanningTree();
	std::vector<long long> key(cities.size(), LLONG_MAX);
	std::vector<bool> inTree(cities.size(), false);
	tree.parent.assign(cities.size(), 0);
	key[0] = 0;
	for (std::size_t step = 0; step < cities.size(); step++) {
		std::size_t newCity = extractMin(key, inTree);
		tree.order.push_back(newCity);
		tree.weight += key[newCity];
		for (std::size_t city = 0; city < cities.size(); city++) {
			if (!inTree[city]) {
				long long edgeWeight = computeDistance(cities[newCity], cities[city]);
				if (edgeWeight < key[city]) {
					key[city] = edgeWeight;
					tree.parent[city] = newCity;
				}
			}
		}
	}
	return tree;
}

/*
 * Visita el árbol en preorden (DFS) a partir de una ciudad: la anota en el recorrido y
 * luego visita a cada uno de sus hijos. Equivale a caminar alrededor del árbol y
 * saltarse las ciudades que ya se visitaron.
 * @param children children[v] son los hijos de la ciudad v en el árbol
 * @param city ciudad que se visita
 * @param tour recorrido que se va armando
 * @return nada (agrega las ciudades a tour)
 * Complejidad: O(n) en tiempo en total, porque cada ciudad se visita una vez, y O(n) en
 * espacio por la recursión.
 */
void preorderWalk(const std::vector<std::vector<std::size_t>> &children, std::size_t city, std::vector<std::size_t> &tour) {
	tour.push_back(city);
	for (std::size_t position = 0; position < children[city].size(); position++) {
		preorderWalk(children, children[city][position], tour);
	}
}

/*
 * Heurística del árbol de expansión mínima (MST-TSP): arma las listas de hijos del árbol
 * (en el orden en que entraron las ciudades) y lo recorre en preorden desde la raíz. Como
 * CEIL_2D con coordenadas enteras (como las de dsj1000) cumple la desigualdad del
 * triángulo, el recorrido cuesta a lo más el doble del peso del árbol.
 * @param tree árbol de expansión mínima de la instancia
 * @return orden en que se visitan las ciudades
 * Complejidad: O(n) en tiempo y espacio.
 */
std::vector<std::size_t> spanningTreeTour(const SpanningTree &tree) {
	std::vector<std::vector<std::size_t>> children(tree.parent.size(), std::vector<std::size_t>());
	std::vector<std::size_t> tour = {};
	for (std::size_t position = 1; position < tree.order.size(); position++) {
		std::size_t city = tree.order[position];
		children[tree.parent[city]].push_back(city);
	}
	preorderWalk(children, tree.order[0], tour);
	return tour;
}

/*
 * Lee la instancia, la resuelve con el árbol de expansión mínima e imprime el resultado
 * y el peso del árbol.
 * @return 0 al terminar
 * Complejidad: O(L + n^2) en tiempo y O(n) en espacio.
 */
int main() {
	std::vector<City> cities = readCities();
	if (cities.empty()) {
		std::cout << "No se encontraron ciudades en la entrada." << std::endl;
	} else {
		SpanningTree tree = primMinimumSpanningTree(cities);
		std::vector<std::size_t> tour = spanningTreeTour(tree);
		printTour("MST-TSP", cities, tour, computeTourCost(cities, tour));
		std::cout << "Peso del MST: " << tree.weight << std::endl;
	}
	return 0;
}
