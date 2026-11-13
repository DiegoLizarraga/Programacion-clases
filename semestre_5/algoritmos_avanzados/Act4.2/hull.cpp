// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Convex Hulls in Practice)
// Envolvente convexa de puntos con coordenadas enteras con dos algoritmos vistos en clase:
// Graham scan (ordenar por angulo y limpiar con una pila) y Jarvis march (gift wrapping).
// Los dos usan solo la prueba de orientacion exacta orient (nada de flotantes ni atan2)
// y siguen la convencion de salida descrita en hull.hpp.
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#include "hull.hpp"
#include <cstddef>

// Comparador por angulo alrededor de origin, construido con orient: a va antes que b si
// origin -> a -> b es vuelta a la izquierda; si estan en la misma direccion, va antes el mas cercano.
// Es un orden estricto valido porque todos los puntos quedan arriba de origin (o a su derecha
// sobre la horizontal), asi que los angulos estan en [0, pi) y "vuelta a la izquierda" nunca da la vuelta.
struct AngleComparator {
	Pt origin;

	// Recibe: a y b, los puntos a comparar
	// Regresa: true si a va antes que b en el orden angular
	// Complejidad: O(1)
	bool operator()(const Pt &a, const Pt &b) const {
		long long turn = orient(origin, a, b);
		bool goesBefore = turn > 0;
		if (turn == 0) {
			goesBefore = dist2(origin, a) < dist2(origin, b);
		}
		return goesBefore;
	}
};

// Ordena los puntos con el orden "mas bajo, luego mas a la izquierda" y quita los repetidos.
// Recibe: points, el arreglo de puntos (se modifica)
// Regresa: nada; al terminar points[0] es el punto mas bajo
// Complejidad: O(n log n)
static void removeDuplicates(std::vector<Pt> &points) {
	std::sort(points.begin(), points.end());
	points.erase(std::unique(points.begin(), points.end()), points.end());
}

// Graham scan: 1) quita repetidos (si quedan menos de 3 puntos, esos son la respuesta);
// 2) p0 = el punto mas bajo; 3) ordena los demas por angulo alrededor de p0;
// 4) los recorre con una pila y, antes de meter cada punto, saca el tope mientras los dos
// de arriba y el nuevo no den vuelta a la izquierda (orient <= 0).
// Recibe: P, los puntos (copia)
// Regresa: los vertices de la envolvente en sentido antihorario desde el punto mas bajo
// Complejidad: O(n log n) por los ordenamientos; el recorrido es O(n) porque cada punto
// entra una vez a la pila y sale a lo mas una vez
std::vector<Pt> graham(std::vector<Pt> P) {
	removeDuplicates(P);
	std::vector<Pt> hull;
	if (P.size() < 3) {
		hull = P;
	} else {
		std::sort(P.begin() + 1, P.end(), AngleComparator{P[0]});
		hull.push_back(P[0]);
		for (std::size_t i = 1; i < P.size(); i++) {
			while (hull.size() >= 2 && orient(hull[hull.size() - 2], hull.back(), P[i]) <= 0) {
				hull.pop_back();
			}
			hull.push_back(P[i]);
		}
	}
	return hull;
}

// Jarvis march: empieza en el punto mas bajo y, desde el vertice actual, toma como siguiente
// el punto que deja a todos los demas a su izquierda: recorre todos los puntos y cambia de
// candidato cuando uno queda a la derecha de actual -> candidato (orient < 0); si queda
// colineal, se queda con el mas lejano para no reportar puntos a mitad de una arista.
// Termina al regresar al punto inicial. Los repetidos no estorban: un repetido del candidato
// esta a la misma distancia y uno del vertice actual esta a distancia 0, asi que no se eligen.
// Recibe: P, los puntos (copia); tests, donde guardar el numero de pruebas orient (puede ser nulo)
// Regresa: los vertices de la envolvente en sentido antihorario desde el punto mas bajo
// Complejidad: O(nh), con h = numero de vertices de la envolvente (n pruebas por vertice)
std::vector<Pt> jarvis(std::vector<Pt> P, long long *tests) {
	long long testCount = 0;
	std::vector<Pt> hull;
	if (!P.empty()) {
		Pt start = *std::min_element(P.begin(), P.end());
		Pt current = start;
		do {
			hull.push_back(current);
			Pt candidate = current;
			for (std::size_t r = 0; r < P.size(); r++) {
				long long turn = orient(current, candidate, P[r]);
				testCount++;
				bool isFartherOnSameLine = turn == 0 && dist2(current, P[r]) > dist2(current, candidate);
				if (turn < 0 || isFartherOnSameLine) {
					candidate = P[r];
				}
			}
			current = candidate;
		} while (!(current == start));
	}
	if (tests != nullptr) {
		*tests = testCount;
	}
	return hull;
}
