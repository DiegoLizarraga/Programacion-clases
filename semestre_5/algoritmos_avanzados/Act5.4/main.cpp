// Actividad 5.4 - Recocido simulado (Simulated Annealing) para el problema del viajero (TSP)
// Lee las ciudades (cuantas son y luego numero, x, y de cada una) y busca un recorrido corto que
// pase por todas una vez y regrese al inicio. Empieza con un recorrido al azar y lo va cambiando:
// si el cambio mejora lo acepta, y si empeora lo acepta a veces, segun la temperatura. La
// temperatura va bajando hasta que ya no se mueve nada (se congela).
// Imprime el recorrido (empieza y termina en la primera ciudad del archivo) y su costo.
// Es una heuristica: da un recorrido muy bueno pero no garantiza que sea el optimo.
// Si la entrada no sirve imprime "Invalid input".
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 01/12/2026

// Pruebas (estan en tests/ y se corren con bash run_tests.sh):
// Funcionalidad 1, encontrar un recorrido corto:
// 1. caso01_berlin52: el archivo de la actividad -> 7544.37, que es el optimo conocido
// 2. caso02_circulo100: 100 ciudades revueltas sobre un circulo de radio 1000 (ejemplo 4.1 del
//    articulo de Cerny) -> darle la vuelta al circulo, 6282.15
// 3. caso03_al_azar10: 10 ciudades al azar -> 266.91, el optimo (revisado con Held-Karp)
// 4. caso04_dos_grupos: dos grupos de ciudades muy separados, numeradas alternadas (como el ejemplo
//    4.4 del articulo) -> solo brinca de un grupo al otro dos veces
// Funcionalidad 2, casos extremos:
// 5. caso05_n1: una sola ciudad -> costo 0
// 6. caso06_n2: dos ciudades -> ida y vuelta
// 7. caso07_cuadrado_cruzado: 4 ciudades que en el orden del archivo se cruzan -> el cuadrado
// 8. caso08_mismo_punto: todas las ciudades en el mismo lugar -> costo 0
// Funcionalidad 3, leer la entrada:
// 9. caso09_n0: cero ciudades -> Invalid input
// 10. caso10_faltan_ciudades: dice 5 pero vienen 3 -> Invalid input
// 11. caso11_texto: una coordenada no es numero -> Invalid input
// 12. caso12_vacio: archivo vacio -> Invalid input

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// semilla fija para que siempre salga lo mismo con la misma entrada
const unsigned int SEED = 2026;

// calendario de enfriamiento: alfa, movimientos por ciudad en cada temperatura, que parte de los
// movimientos malos se acepta al inicio, cuando parar y cuantos niveles sin cambios es congelado
const double ALPHA = 0.99;
const int MOVES_PER_CITY = 100;
const double INITIAL_ACCEPTANCE = 0.8;
const double MIN_TEMPERATURE_FACTOR = 0.00001;
const int FROZEN_LEVELS = 5;

// con 3 ciudades o menos solo hay un recorrido posible
const int MIN_CITIES_TO_ANNEAL = 4;

const double EPSILON = 0.000000001;
const std::string INVALID_MESSAGE = "Invalid input";

struct City {
	int id = 0;
	double x = 0.0;
	double y = 0.0;
};

// Un movimiento: voltear el pedazo del recorrido que va de la posicion first a la last.
struct Move {
	int first = 0;
	int last = 0;
};

// Lee las ciudades.
// Recibe: cities, donde se guardan
// Regresa: true si vinieron todas las que dice el primer renglon (al menos una)
// Complejidad: O(N) en tiempo y espacio
bool readCities(std::vector<City> &cities) {
	int size = 0;
	bool valid = std::cin >> size && size >= 1;
	int count = 0;
	while (valid && count < size) {
		City city;
		valid = static_cast<bool>(std::cin >> city.id >> city.x >> city.y);
		cities.push_back(city);
		count++;
	}
	return valid;
}

// Distancia en linea recta entre dos ciudades.
// Recibe: a y b, las ciudades
// Regresa: la distancia euclidiana
// Complejidad: O(1) en tiempo y espacio
double distanceBetween(const City &a, const City &b) {
	double dx = a.x - b.x;
	double dy = a.y - b.y;
	return std::sqrt(dx * dx + dy * dy);
}

// Suma todo el recorrido, contando el regreso al inicio.
// Recibe: cities, las ciudades; tour, el orden en que se visitan (indices de cities)
// Regresa: el costo del recorrido
// Complejidad: O(N) en tiempo y O(1) en espacio
double tourCost(const std::vector<City> &cities, const std::vector<int> &tour) {
	double cost = 0.0;
	int size = tour.size();
	for (int index = 0; index < size; index++) {
		cost += distanceBetween(cities[tour[index]], cities[tour[(index + 1) % size]]);
	}
	return cost;
}

// Saca un entero al azar entre 0 y limit - 1.
// Recibe: limit, cuantos valores hay; generator, el generador de numeros al azar
// Regresa: el entero
// Complejidad: O(1) en tiempo y espacio
int randomInteger(int limit, std::mt19937 &generator) {
	return generator() % limit;
}

// Saca un numero al azar entre 0 y 1 (sin llegar a 1).
// Recibe: generator, el generador de numeros al azar
// Regresa: el numero
// Complejidad: O(1) en tiempo y espacio
double randomReal(std::mt19937 &generator) {
	return generator() / 4294967296.0;
}

// Arma el recorrido inicial: todas las ciudades en un orden al azar.
// Recibe: size, cuantas ciudades hay; generator, el generador de numeros al azar
// Regresa: el recorrido
// Complejidad: O(N) en tiempo y espacio
std::vector<int> randomTour(int size, std::mt19937 &generator) {
	std::vector<int> tour(size, 0);
	for (int index = 0; index < size; index++) {
		tour[index] = index;
	}
	for (int index = size - 1; index > 0; index--) {
		std::swap(tour[index], tour[randomInteger(index + 1, generator)]);
	}
	return tour;
}

// Escoge un vecino al azar: dos posiciones distintas, las puntas del pedazo que se va a voltear.
// Recibe: size, cuantas ciudades hay (al menos 2); generator, el generador de numeros al azar
// Regresa: el movimiento
// Complejidad: O(1) en tiempo y espacio
Move randomMove(int size, std::mt19937 &generator) {
	int i = randomInteger(size, generator);
	int j = (i + 1 + randomInteger(size - 1, generator)) % size;
	Move move;
	move.first = std::min(i, j);
	move.last = std::max(i, j);
	return move;
}

// Cuanto cambia el costo si se voltea un pedazo. Solo cambian las dos aristas de las puntas,
// por eso no hace falta volver a sumar todo el recorrido. Voltearlo completo no cambia nada.
// Recibe: cities, las ciudades; tour, el recorrido; move, el pedazo a voltear
// Regresa: deltaE, positivo si empeora y negativo si mejora
// Complejidad: O(1) en tiempo y espacio
double deltaCost(const std::vector<City> &cities, const std::vector<int> &tour, const Move &move) {
	int size = tour.size();
	double deltaE = 0.0;
	if (move.last - move.first < size - 1) {
		const City &before = cities[tour[(move.first + size - 1) % size]];
		const City &first = cities[tour[move.first]];
		const City &last = cities[tour[move.last]];
		const City &after = cities[tour[(move.last + 1) % size]];
		double removed = distanceBetween(before, first) + distanceBetween(last, after);
		double added = distanceBetween(before, last) + distanceBetween(first, after);
		deltaE = added - removed;
	}
	return deltaE;
}

// Voltea un pedazo del recorrido.
// Recibe: tour, el recorrido (se modifica); move, el pedazo a voltear
// Regresa: nada
// Complejidad: O(N) en tiempo y O(1) en espacio
void applyMove(std::vector<int> &tour, const Move &move) {
	std::reverse(tour.begin() + move.first, tour.begin() + move.last + 1);
}

// Regla de Metropolis: si mejora (o queda igual) siempre se acepta; si empeora se acepta con
// probabilidad e^(-deltaE / T), o sea casi siempre en caliente y casi nunca en frio.
// Recibe: deltaE, lo que cambia el costo; temperature, la temperatura; generator, el generador
// Regresa: true si se acepta el movimiento
// Complejidad: O(1) en tiempo y espacio
bool isAccepted(double deltaE, double temperature, std::mt19937 &generator) {
	return deltaE <= 0.0 || randomReal(generator) < std::exp(-deltaE / temperature);
}

// Calcula la temperatura inicial T0 para que al principio se acepte como el 80% de los movimientos
// malos. Da un paseo al azar, saca el promedio de lo que empeoran y despeja T de
// e^(-promedio / T) = 0.8.
// Recibe: cities, las ciudades; tour, el recorrido inicial (copia); generator, el generador
// Regresa: T0, o 0 si ningun movimiento empeora (por ejemplo, todas en el mismo punto)
// Complejidad: O(N^2) en tiempo (100N movimientos de O(N)) y O(N) en espacio
double initialTemperature(const std::vector<City> &cities, std::vector<int> tour, std::mt19937 &generator) {
	int size = tour.size();
	int moves = MOVES_PER_CITY * size;
	double worseSum = 0.0;
	int worseCount = 0;
	for (int count = 0; count < moves; count++) {
		Move move = randomMove(size, generator);
		double deltaE = deltaCost(cities, tour, move);
		if (deltaE > EPSILON) {
			worseSum += deltaE;
			worseCount++;
		}
		applyMove(tour, move);
	}
	double temperature = 0.0;
	if (worseCount > 0) {
		temperature = -(worseSum / worseCount) / std::log(INITIAL_ACCEPTANCE);
	}
	return temperature;
}

// Hace los L = 100N movimientos de un nivel, todos con la misma temperatura, y guarda el mejor
// recorrido que se ha visto.
// Recibe: cities, las ciudades; current y currentCost, el recorrido actual y su costo (se modifican);
// best y bestCost, el mejor recorrido y su costo (se modifican); temperature, la temperatura del
// nivel; generator, el generador
// Regresa: true si se acepto algun movimiento que cambio el costo
// Complejidad: O(N^2) en tiempo (100N movimientos, y aceptar uno cuesta O(N)) y O(1) en espacio
bool runLevel(const std::vector<City> &cities, std::vector<int> &current, double &currentCost,
		std::vector<int> &best, double &bestCost, double temperature, std::mt19937 &generator) {
	int size = current.size();
	int moves = MOVES_PER_CITY * size;
	bool changed = false;
	for (int count = 0; count < moves; count++) {
		Move move = randomMove(size, generator);
		double deltaE = deltaCost(cities, current, move);
		if (isAccepted(deltaE, temperature, generator)) {
			applyMove(current, move);
			currentCost += deltaE;
			changed = changed || std::fabs(deltaE) > EPSILON;
			if (currentCost < bestCost - EPSILON) {
				best = current;
				bestCost = currentCost;
			}
		}
	}
	return changed;
}

// Recocido simulado: empieza caliente en T0, hace un nivel de L movimientos, enfria T = alfa * T
// y repite. Para cuando se congela (varios niveles seguidos sin cambios) o T ya es casi 0.
// Recibe: cities, las ciudades; generator, el generador de numeros al azar
// Regresa: el mejor recorrido que encontro (indices de cities)
// Complejidad: O(K * N^2) en tiempo, con K niveles de temperatura. K es a lo mas
// log(0.00001) / log(0.99), unos 1150, sin importar N. O(N) en espacio
std::vector<int> simulatedAnnealing(const std::vector<City> &cities, std::mt19937 &generator) {
	std::vector<int> current = randomTour(cities.size(), generator);
	std::vector<int> best = current;
	int size = cities.size();
	if (size >= MIN_CITIES_TO_ANNEAL) {
		double currentCost = tourCost(cities, current);
		double bestCost = currentCost;
		double temperature = initialTemperature(cities, current, generator);
		double minTemperature = temperature * MIN_TEMPERATURE_FACTOR;
		int quietLevels = 0;
		while (temperature > minTemperature && quietLevels < FROZEN_LEVELS) {
			bool changed = runLevel(cities, current, currentCost, best, bestCost, temperature, generator);
			quietLevels = changed ? 0 : quietLevels + 1;
			temperature *= ALPHA;
		}
	}
	return best;
}

// Acomoda el recorrido para que empiece en la primera ciudad del archivo. Como se puede recorrer
// en los dos sentidos, deja el que sigue con la ciudad que venia antes en el archivo.
// Recibe: tour, el recorrido (se modifica)
// Regresa: nada
// Complejidad: O(N) en tiempo y O(1) en espacio
void normalizeTour(std::vector<int> &tour) {
	std::rotate(tour.begin(), std::find(tour.begin(), tour.end(), 0), tour.end());
	if (tour.size() > 1 && tour[1] > tour.back()) {
		std::reverse(tour.begin() + 1, tour.end());
	}
}

// Imprime el recorrido con los numeros de las ciudades (regresando al inicio) y el costo.
// Recibe: cities, las ciudades; tour, el recorrido
// Regresa: nada
// Complejidad: O(N) en tiempo y O(1) en espacio
void printTour(const std::vector<City> &cities, const std::vector<int> &tour) {
	std::cout << "Recorrido:";
	for (int city : tour) {
		std::cout << " " << cities[city].id;
	}
	std::cout << " " << cities[tour[0]].id << "\n";
	std::cout << "Costo: " << std::fixed << std::setprecision(2) << tourCost(cities, tour) << "\n";
}

// Lee las ciudades, corre el recocido simulado e imprime el recorrido.
// Regresa: 0
// Complejidad: O(K * N^2) en tiempo por el recocido y O(N) en espacio
int main() {
	std::vector<City> cities;
	if (readCities(cities)) {
		std::mt19937 generator(SEED);
		std::vector<int> tour = simulatedAnnealing(cities, generator);
		normalizeTour(tour);
		printTour(cities, tour);
	} else {
		std::cout << INVALID_MESSAGE << std::endl;
	}
	return 0;
}
