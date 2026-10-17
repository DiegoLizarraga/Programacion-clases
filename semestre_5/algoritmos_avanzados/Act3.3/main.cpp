/*
 * Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
 * main.cpp: resuelve la misma instancia con las tres heurísticas y muestra los tres
 * resultados para compararlos: vecino más cercano (NN-TSP), cheapest-link
 * (Cheapest-link-TSP) y árbol de expansión mínima (MST-TSP). Lee una instancia en formato
 * TSPLIB de la entrada estándar (por ejemplo, ./main < dsj1000.tsp). Las funciones son las
 * mismas de main_NN.cpp, main_CL.cpp y main_MST.cpp, donde cada heurística es un
 * programa aparte.
 * En las complejidades, n es el número de ciudades y L el tamaño de la entrada.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 16/10/2026
 */

#include <algorithm>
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

/* Arista del grafo completo entre dos ciudades (first < second) y su costo. */
struct Edge {
	long long cost = 0;
	std::size_t first = 0;
	std::size_t second = 0;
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
 * Busca la ciudad no visitada más cercana a la ciudad actual. Si hay un empate, se queda
 * con la que aparece primero en el archivo.
 * @param cities ciudades de la instancia
 * @param currentCity ciudad donde está el agente
 * @param visited visited[i] es true si la ciudad i ya está en el recorrido
 * @return la ciudad no visitada más cercana
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
std::size_t findNearestCity(const std::vector<City> &cities, std::size_t currentCity, const std::vector<bool> &visited) {
	std::size_t nearestCity = cities.size();
	long long nearestDistance = 0;
	for (std::size_t city = 0; city < cities.size(); city++) {
		if (!visited[city]) {
			long long distance = computeDistance(cities[currentCity], cities[city]);
			if (nearestCity == cities.size() || distance < nearestDistance) {
				nearestCity = city;
				nearestDistance = distance;
			}
		}
	}
	return nearestCity;
}

/*
 * Heurística del vecino más cercano (NN-TSP): empieza en la primera ciudad del archivo,
 * siempre avanza a la ciudad no visitada más cercana y al final regresa al inicio.
 * @param cities ciudades de la instancia (al menos una)
 * @return orden en que se visitan las ciudades
 * Complejidad: O(n^2) en tiempo (n - 1 búsquedas de O(n)) y O(n) en espacio.
 */
std::vector<std::size_t> nearestNeighborTour(const std::vector<City> &cities) {
	std::vector<bool> visited(cities.size(), false);
	std::vector<std::size_t> tour(1, 0);
	visited[0] = true;
	for (std::size_t step = 1; step < cities.size(); step++) {
		std::size_t nextCity = findNearestCity(cities, tour.back(), visited);
		visited[nextCity] = true;
		tour.push_back(nextCity);
	}
	return tour;
}

/*
 * Orden de las aristas: primero por costo y, si empatan, por sus ciudades, para que el
 * resultado sea siempre el mismo.
 * @param left primera arista
 * @param right segunda arista
 * @return true si left va antes que right
 * Complejidad: O(1) en tiempo y espacio.
 */
bool isCheaperEdge(const Edge &left, const Edge &right) {
	bool goesFirst = false;
	if (left.cost != right.cost) {
		goesFirst = left.cost < right.cost;
	} else if (left.first != right.first) {
		goesFirst = left.first < right.first;
	} else {
		goesFirst = left.second < right.second;
	}
	return goesFirst;
}

/*
 * Arma las n(n - 1) / 2 aristas del grafo completo y las ordena de la más barata a la
 * más cara, como en Kruskal.
 * @param cities ciudades de la instancia
 * @return todas las aristas ordenadas por costo
 * Complejidad: O(n^2 log n) en tiempo (ordenar las aristas) y O(n^2) en espacio.
 */
std::vector<Edge> buildSortedEdges(const std::vector<City> &cities) {
	std::vector<Edge> edges = {};
	for (std::size_t first = 0; first < cities.size(); first++) {
		for (std::size_t second = first + 1; second < cities.size(); second++) {
			Edge edge = Edge();
			edge.cost = computeDistance(cities[first], cities[second]);
			edge.first = first;
			edge.second = second;
			edges.push_back(edge);
		}
	}
	std::sort(edges.begin(), edges.end(), isCheaperEdge);
	return edges;
}

/*
 * MAKE-SET de todas las ciudades: cada ciudad empieza sola en su propio conjunto. Cada
 * conjunto es un camino del recorrido que se va armando.
 * @param cityCount número de ciudades
 * @return setOf, donde setOf[i] es el conjunto de la ciudad i (al inicio, i)
 * Complejidad: O(n) en tiempo y espacio.
 */
std::vector<std::size_t> makeSets(std::size_t cityCount) {
	std::vector<std::size_t> setOf(cityCount, 0);
	for (std::size_t city = 0; city < cityCount; city++) {
		setOf[city] = city;
	}
	return setOf;
}

/*
 * FIND-SET: regresa el conjunto al que pertenece una ciudad.
 * @param setOf setOf[i] es el conjunto de la ciudad i
 * @param city ciudad que se busca
 * @return conjunto de la ciudad
 * Complejidad: O(1) en tiempo y espacio.
 */
std::size_t findSet(const std::vector<std::size_t> &setOf, std::size_t city) {
	return setOf[city];
}

/*
 * UNION: junta los conjuntos de dos ciudades; todas las ciudades del conjunto de second
 * pasan al conjunto de first.
 * @param setOf setOf[i] es el conjunto de la ciudad i; aquí se actualiza
 * @param first ciudad del primer conjunto
 * @param second ciudad del segundo conjunto
 * @return nada (actualiza setOf)
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
void unionSets(std::vector<std::size_t> &setOf, std::size_t first, std::size_t second) {
	std::size_t oldSet = setOf[second];
	std::size_t newSet = setOf[first];
	for (std::size_t city = 0; city < setOf.size(); city++) {
		if (setOf[city] == oldSet) {
			setOf[city] = newSet;
		}
	}
}

/*
 * Escoge las aristas de cheapest-link: recorre las aristas de la más barata a la más
 * cara y acepta una arista si sus dos ciudades tienen menos de dos aristas y si no
 * cierra un ciclo, es decir, si sus ciudades están en conjuntos distintos (FIND-SET),
 * igual que en Kruskal. Termina al aceptar n - 1 aristas, que forman un camino que pasa
 * por todas las ciudades.
 * @param cities ciudades de la instancia (al menos una)
 * @return neighbors, donde neighbors[i] son las ciudades unidas a la ciudad i
 * Complejidad: O(n^2 log n) en tiempo (ordenar las aristas; las n - 1 uniones cuestan
 * O(n^2) en total) y O(n^2) en espacio.
 */
std::vector<std::vector<std::size_t>> selectCheapestLinks(const std::vector<City> &cities) {
	std::vector<Edge> edges = buildSortedEdges(cities);
	std::vector<std::vector<std::size_t>> neighbors(cities.size(), std::vector<std::size_t>());
	std::vector<std::size_t> setOf = makeSets(cities.size());
	std::size_t acceptedEdges = 0;
	std::size_t edgeIndex = 0;
	while (acceptedEdges + 1 < cities.size() && edgeIndex < edges.size()) {
		const Edge &edge = edges[edgeIndex];
		bool bothFree = neighbors[edge.first].size() < 2 && neighbors[edge.second].size() < 2;
		if (bothFree && findSet(setOf, edge.first) != findSet(setOf, edge.second)) {
			neighbors[edge.first].push_back(edge.second);
			neighbors[edge.second].push_back(edge.first);
			unionSets(setOf, edge.first, edge.second);
			acceptedEdges++;
		}
		edgeIndex++;
	}
	return neighbors;
}

/*
 * Cierra el circuito: une las dos ciudades que quedaron con una sola arista, que son
 * los extremos del camino.
 * @param neighbors neighbors[i] son las ciudades unidas a la ciudad i; aquí se agrega
 * la arista que cierra el circuito
 * @return nada (agrega la arista a neighbors)
 * Complejidad: O(n) en tiempo y O(1) en espacio.
 */
void closeCircuit(std::vector<std::vector<std::size_t>> &neighbors) {
	std::vector<std::size_t> pathEnds = {};
	for (std::size_t city = 0; city < neighbors.size(); city++) {
		if (neighbors[city].size() == 1) {
			pathEnds.push_back(city);
		}
	}
	if (pathEnds.size() == 2) {
		neighbors[pathEnds[0]].push_back(pathEnds[1]);
		neighbors[pathEnds[1]].push_back(pathEnds[0]);
	}
}

/*
 * Recorre el circuito desde la primera ciudad del archivo: en cada paso avanza al vecino
 * que no es la ciudad de la que viene.
 * @param neighbors neighbors[i] son las dos ciudades unidas a la ciudad i en el circuito
 * @return orden en que se visitan las ciudades
 * Complejidad: O(n) en tiempo y espacio.
 */
std::vector<std::size_t> walkCircuit(const std::vector<std::vector<std::size_t>> &neighbors) {
	std::vector<std::size_t> tour(1, 0);
	std::size_t previousCity = 0;
	std::size_t currentCity = 0;
	for (std::size_t step = 1; step < neighbors.size(); step++) {
		std::size_t nextCity = neighbors[currentCity][0];
		if (nextCity == previousCity) {
			nextCity = neighbors[currentCity][1];
		}
		tour.push_back(nextCity);
		previousCity = currentCity;
		currentCity = nextCity;
	}
	return tour;
}

/*
 * Heurística cheapest-link (Cheapest-link-TSP): escoge las aristas más baratas que se
 * pueden usar, cierra el circuito y lo recorre.
 * @param cities ciudades de la instancia (al menos una)
 * @return orden en que se visitan las ciudades
 * Complejidad: O(n^2 log n) en tiempo y O(n^2) en espacio.
 */
std::vector<std::size_t> cheapestLinkTour(const std::vector<City> &cities) {
	std::vector<std::vector<std::size_t>> neighbors = selectCheapestLinks(cities);
	closeCircuit(neighbors);
	return walkCircuit(neighbors);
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
 * Lee la instancia, la resuelve con las tres heurísticas e imprime los tres resultados,
 * uno después del otro y separados por una línea en blanco, para compararlos.
 * @return 0 al terminar
 * Complejidad: O(L + n^2 log n) en tiempo y O(n^2) en espacio, por cheapest-link.
 */
int main() {
	std::vector<City> cities = readCities();
	if (cities.empty()) {
		std::cout << "No se encontraron ciudades en la entrada." << std::endl;
	} else {
		std::vector<std::size_t> nearestTour = nearestNeighborTour(cities);
		printTour("NN-TSP", cities, nearestTour, computeTourCost(cities, nearestTour));
		std::cout << std::endl;

		std::vector<std::size_t> cheapestTour = cheapestLinkTour(cities);
		printTour("Cheapest-link-TSP", cities, cheapestTour, computeTourCost(cities, cheapestTour));
		std::cout << std::endl;

		SpanningTree tree = primMinimumSpanningTree(cities);
		std::vector<std::size_t> treeTour = spanningTreeTour(tree);
		printTour("MST-TSP", cities, treeTour, computeTourCost(cities, treeTour));
		std::cout << "Peso del MST: " << tree.weight << std::endl;
	}
	return 0;
}
