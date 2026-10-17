/*
 * Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
 * subset_generator.cpp: genera las instancias del experimento. Lee dsj1000.tsp de la
 * entrada estándar y escribe en la salida estándar una instancia TSPLIB con N ciudades
 * escogidas al azar con la semilla dada, por ejemplo:
 * ./subset_generator 100 1 < dsj1000.tsp > dsj1000_n100_s1.tsp
 * Usa std::mt19937, que da los mismos números aleatorios con cualquier compilador (rand()
 * da números distintos en Windows y en Linux), así que las instancias se pueden repetir.
 * En las complejidades, n es el número de ciudades del archivo, m el número de ciudades
 * escogidas (N) y L el tamaño de la entrada.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 16/10/2026
 */

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

/* Semilla más grande que se acepta (el entero de 32 bits con signo más grande). */
const long long MAX_SEED = 2147483647;

/*
 * Lee el archivo de la entrada estándar: se salta el encabezado hasta NODE_COORD_SECTION
 * y guarda cada línea de ciudad ("id x y") tal como viene, hasta llegar a EOF.
 * @return las líneas de las ciudades en el orden del archivo
 * Complejidad: O(L) en tiempo y espacio.
 */
std::vector<std::string> readCityLines() {
	std::vector<std::string> cityLines = {};
	std::string line = "";
	bool sectionFound = false;
	bool endFound = false;
	while (!endFound && std::getline(std::cin, line)) {
		if (line.find("EOF") != std::string::npos) {
			endFound = true;
		} else if (sectionFound && !line.empty()) {
			cityLines.push_back(line);
		} else if (line.find("NODE_COORD_SECTION") != std::string::npos) {
			sectionFound = true;
		}
	}
	return cityLines;
}

/*
 * Escoge sampleSize ciudades distintas al azar: llena las primeras sampleSize posiciones,
 * cada una con una ciudad escogida al azar entre las que faltan (se intercambia con la
 * posición actual). Las posiciones escogidas se ordenan para que las ciudades conserven
 * el orden del archivo original.
 * @param cityCount número de ciudades del archivo
 * @param sampleSize número de ciudades que se escogen (entre 1 y cityCount)
 * @param seed semilla del generador de números aleatorios
 * @return posiciones de las ciudades escogidas, de menor a mayor
 * Complejidad: O(n + m log m) en tiempo y O(n) en espacio.
 */
std::vector<std::size_t> chooseRandomCities(std::size_t cityCount, std::size_t sampleSize, unsigned int seed) {
	std::vector<std::size_t> positions(cityCount, 0);
	std::mt19937 generator(seed);
	for (std::size_t position = 0; position < cityCount; position++) {
		positions[position] = position;
	}
	for (std::size_t position = 0; position < sampleSize; position++) {
		std::size_t randomValue = generator();
		std::size_t chosen = position + randomValue % (cityCount - position);
		std::swap(positions[position], positions[chosen]);
	}
	positions.resize(sampleSize);
	std::sort(positions.begin(), positions.end());
	return positions;
}

/*
 * Escribe la nueva instancia en formato TSPLIB: encabezado, las líneas de las ciudades
 * escogidas y EOF.
 * @param cityLines líneas de las ciudades del archivo original
 * @param chosenCities posiciones de las ciudades escogidas
 * @param seed semilla con la que se escogieron (se anota en el nombre)
 * @return nada (solo escribe en la salida estándar)
 * Complejidad: O(m) en tiempo y O(1) en espacio.
 */
void writeInstance(const std::vector<std::string> &cityLines, const std::vector<std::size_t> &chosenCities, unsigned int seed) {
	std::cout << "NAME : dsj1000_n" << chosenCities.size() << "_s" << seed << std::endl;
	std::cout << "COMMENT : " << chosenCities.size() << " ciudades de dsj1000 escogidas al azar con la semilla " << seed << std::endl;
	std::cout << "TYPE : TSP" << std::endl;
	std::cout << "DIMENSION : " << chosenCities.size() << std::endl;
	std::cout << "EDGE_WEIGHT_TYPE : CEIL_2D" << std::endl;
	std::cout << "NODE_COORD_SECTION" << std::endl;
	for (std::size_t position = 0; position < chosenCities.size(); position++) {
		std::cout << cityLines[chosenCities[position]] << std::endl;
	}
	std::cout << "EOF" << std::endl;
}

/*
 * Lee N y la semilla de la línea de comandos y las ciudades de la entrada estándar,
 * escoge las ciudades y escribe la nueva instancia. Si los argumentos no son válidos,
 * muestra cómo se usa el programa.
 * @param argc número de argumentos
 * @param argv argumentos: nombre del programa, N y semilla
 * @return 0 si se escribió la instancia, 1 si los argumentos no son válidos
 * Complejidad: O(L + m log m) en tiempo y O(L) en espacio.
 */
int main(int argc, char *argv[]) {
	int exitCode = 1;
	long long sampleSize = 0;
	long long seed = -1;
	std::vector<std::string> cityLines = {};
	if (argc == 3) {
		sampleSize = std::strtoll(argv[1], nullptr, 10);
		seed = std::strtoll(argv[2], nullptr, 10);
		cityLines = readCityLines();
	}
	if (sampleSize >= 1 && static_cast<std::size_t>(sampleSize) <= cityLines.size() && seed >= 0 && seed <= MAX_SEED) {
		std::vector<std::size_t> chosenCities = chooseRandomCities(cityLines.size(), static_cast<std::size_t>(sampleSize), static_cast<unsigned int>(seed));
		writeInstance(cityLines, chosenCities, static_cast<unsigned int>(seed));
		exitCode = 0;
	} else {
		std::cerr << "Uso: ./subset_generator N semilla < dsj1000.tsp > instancia.tsp" << std::endl;
		std::cerr << "con 1 <= N <= cantidad de ciudades del archivo y 0 <= semilla <= " << MAX_SEED << std::endl;
	}
	return exitCode;
}
