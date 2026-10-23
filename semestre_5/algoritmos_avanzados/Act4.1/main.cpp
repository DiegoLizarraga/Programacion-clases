// Actividad 4.1 - Interseccion de segmentos
// Lee renglones con 4 puntos (x1,y1,x2,y2,x3,y3,x4,y4) y dice si el segmento p1p2 choca
// con el segmento p3p4. Imprime True o False por cada renglon.
// Los renglones vacios se saltan y si uno no trae los 8 numeros imprime "Invalid input".
// Autor: Diego Martin Lizarraga Sanchez - A01647334
// Fecha: 23/10/2026

// Pruebas (estan en tests/ y se corren con bash run_tests.sh):
// 1. caso01_cruce_general: se cruzan normal (en X, con negativos, con decimales y con
//    verticales) -> todos True
// 2. caso02_degenerados_se_tocan: se tocan en una punta, forma de T, encimados en la misma
//    linea, uno adentro del otro, un punto encima del segmento -> todos True
// 3. caso03_sin_interseccion: paralelos, se cruzarian si fueran mas largos, casi se tocan
//    y lejos -> todos False
// 4. caso04_degenerados_no_se_tocan: en la misma linea pero separados y puntos que quedan
//    afuera -> todos False
// 5. caso05_formato_actividad: el formato de la actividad con renglones vacios
//    -> True, False, True, False
// 6. caso06_entrada_vacia: archivo vacio -> no imprime nada
// 7. caso07_renglon_invalido: renglones con 7 y con 9 numeros
//    -> True, Invalid input, False, Invalid input

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// de que lado de la recta queda un punto
const int LEFT = 1;
const int RIGHT = -1;
const int ON_LINE = 0;

// margen para cuando el producto cruz da casi 0 por los decimales
const double EPSILON = 1.0e-9;

// 4 puntos con x y y
const std::size_t COORDINATES_PER_LINE = 8;

const std::string INVALID_MESSAGE = "Invalid input";

struct Point {
	double x = 0.0;
	double y = 0.0;
};

// Dice si pk queda a la izquierda, a la derecha o sobre la recta que va de pi a pj,
// con el signo del producto cruz.
// Recibe: pi y pj (los puntos de la recta) y pk (el punto que se revisa)
// Regresa: LEFT, RIGHT u ON_LINE
// Complejidad: O(1) en tiempo y espacio
int direction(const Point &pi, const Point &pj, const Point &pk) {
	double crossProduct = (pj.x - pi.x) * (pk.y - pi.y) - (pj.y - pi.y) * (pk.x - pi.x);
	int side = ON_LINE;
	if (crossProduct > EPSILON) {
		side = LEFT;
	} else if (crossProduct < -EPSILON) {
		side = RIGHT;
	}
	return side;
}

// Ya sabiendo que pk esta en la misma linea que pi y pj, checa si cae dentro del segmento.
// Recibe: pi y pj (las puntas del segmento) y pk
// Regresa: true si pk esta entre pi y pj
// Complejidad: O(1) en tiempo y espacio
bool onSegment(const Point &pi, const Point &pj, const Point &pk) {
	bool insideX = std::min(pi.x, pj.x) <= pk.x && pk.x <= std::max(pi.x, pj.x);
	bool insideY = std::min(pi.y, pj.y) <= pk.y && pk.y <= std::max(pi.y, pj.y);
	return insideX && insideY;
}

// Checa si el segmento p1p2 choca con el p3p4. Lo normal es que las puntas de cada uno
// queden de lados distintos de la recta del otro. Si una punta queda sobre la recta del
// otro, solo cuenta si cae dentro de ese segmento.
// Recibe: p1 y p2 (primer segmento), p3 y p4 (segundo segmento)
// Regresa: true si se tocan
// Complejidad: O(1) en tiempo y espacio
bool segmentsIntersect(const Point &p1, const Point &p2, const Point &p3, const Point &p4) {
	int sideOfP1 = direction(p3, p4, p1);
	int sideOfP2 = direction(p3, p4, p2);
	int sideOfP3 = direction(p1, p2, p3);
	int sideOfP4 = direction(p1, p2, p4);
	bool generalCase = sideOfP1 * sideOfP2 < 0 && sideOfP3 * sideOfP4 < 0;
	bool p1OnSecond = sideOfP1 == ON_LINE && onSegment(p3, p4, p1);
	bool p2OnSecond = sideOfP2 == ON_LINE && onSegment(p3, p4, p2);
	bool p3OnFirst = sideOfP3 == ON_LINE && onSegment(p1, p2, p3);
	bool p4OnFirst = sideOfP4 == ON_LINE && onSegment(p1, p2, p4);
	return generalCase || p1OnSecond || p2OnSecond || p3OnFirst || p4OnFirst;
}

// Saca los numeros de un renglon (cambia las comas por espacios).
// Recibe: line, el renglon
// Regresa: los numeros en orden
// Complejidad: O(L) en tiempo y espacio, L = largo del renglon
std::vector<double> readCoordinates(std::string line) {
	std::vector<double> coordinates = {};
	double value = 0.0;
	std::replace(line.begin(), line.end(), ',', ' ');
	std::istringstream lineStream(line);
	while (lineStream >> value) {
		coordinates.push_back(value);
	}
	return coordinates;
}

// Junta los numeros de dos en dos para armar los puntos.
// Recibe: coordinates, los numeros del renglon
// Regresa: los puntos
// Complejidad: O(L) en tiempo y espacio
std::vector<Point> toPoints(const std::vector<double> &coordinates) {
	std::vector<Point> points(coordinates.size() / 2);
	for (std::size_t index = 0; index < points.size(); index++) {
		points[index].x = coordinates[2 * index];
		points[index].y = coordinates[2 * index + 1];
	}
	return points;
}

// Lee renglon por renglon e imprime el resultado de cada uno.
// Regresa: 0
// Complejidad: O(N) en tiempo, N = caracteres de la entrada, y O(L) en espacio
int main() {
	std::string line = "";
	while (std::getline(std::cin, line)) {
		std::vector<double> coordinates = readCoordinates(line);
		if (coordinates.size() == COORDINATES_PER_LINE) {
			std::vector<Point> points = toPoints(coordinates);
			bool intersect = segmentsIntersect(points[0], points[1], points[2], points[3]);
			std::cout << (intersect ? "True" : "False") << std::endl;
		} else if (!coordinates.empty()) {
			std::cout << INVALID_MESSAGE << std::endl;
		}
	}
	return 0;
}
