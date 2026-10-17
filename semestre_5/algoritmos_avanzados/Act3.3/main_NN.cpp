/*
 * Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
 * main_NN.cpp: heurística del vecino más cercano (NN-TSP). Lee una instancia en formato
 * TSPLIB de la entrada estándar (por ejemplo, ./main_NN < dsj1000.tsp), arma un recorrido
 * que siempre avanza a la ciudad no visitada más cercana e imprime el recorrido y su costo.
 * En las complejidades, n es el número de ciudades y L el tamaño de la entrada.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 16/10/2026
 */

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
 * Lee la instancia, la resuelve con el vecino más cercano e imprime el resultado.
 * @return 0 al terminar
 * Complejidad: O(L + n^2) en tiempo y O(n) en espacio.
 */
int main() {
	std::vector<City> cities = readCities();
	if (cities.empty()) {
		std::cout << "No se encontraron ciudades en la entrada." << std::endl;
	} else {
		std::vector<std::size_t> tour = nearestNeighborTour(cities);
		printTour("NN-TSP", cities, tour, computeTourCost(cities, tour));
	}
	return 0;
}
