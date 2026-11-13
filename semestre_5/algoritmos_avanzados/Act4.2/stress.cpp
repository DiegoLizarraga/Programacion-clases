// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Part 3: Stress testing against CGAL)
// Compara graham y jarvis contra CGAL::convex_hull_2 en 3000 entradas aleatorias
// (1000 semillas x 3 distribuciones). Segun la semilla, la entrada se queda como sale de gen,
// se le agregan puntos repetidos o se le agregan puntos colineales sobre la arista de abajo.
// Imprime las primeras discrepancias y al final "OK: 0 mismatches" o "FAILED: k mismatches".
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#include "hull.hpp"
#include "gen.hpp"
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/convex_hull_2.h>
#include <iostream>
#include <random>
#include <string>
using K  = CGAL::Exact_predicates_inexact_constructions_kernel;
using P2 = K::Point_2;

const unsigned SEEDS = 1000;
const int MAX_N = 300;
const int MAX_REPORTED = 5;
const long long BOTTOM_Y = -1000000000LL;
const int COLLINEAR_POINTS = 5;

// Envolvente de CGAL con nuestra convencion de salida.
// Convertir a double es exacto porque |coordenada| <= 1e9 < 2^53.
// Recibe: P, los puntos
// Regresa: la envolvente de CGAL rotada para que empiece en el punto mas bajo
// Complejidad: O(n log n)
std::vector<Pt> cgal_hull(const std::vector<Pt> &P) {
	std::vector<P2> in;
	std::vector<P2> out;
	for (const Pt &p : P) {
		in.emplace_back((double)p.x, (double)p.y);
	}
	CGAL::convex_hull_2(in.begin(), in.end(), std::back_inserter(out));
	std::vector<Pt> H;
	for (const P2 &q : out) {
		H.push_back({(long long)q.x(), (long long)q.y()});
	}
	std::rotate(H.begin(), std::min_element(H.begin(), H.end()), H.end());
	return H;
}

// Agrega copias de puntos que ya estan (entre 1 y n copias) y revuelve el arreglo.
// Recibe: P, los puntos (se modifica); generator, el generador aleatorio
// Regresa: nada
// Complejidad: O(n)
void addDuplicates(std::vector<Pt> &P, std::mt19937 &generator) {
	std::uniform_int_distribution<std::size_t> pick(0, P.size() - 1);
	std::size_t copies = 1 + pick(generator);
	for (std::size_t i = 0; i < copies; i++) {
		P.push_back(P[pick(generator)]);
	}
	std::shuffle(P.begin(), P.end(), generator);
}

// Agrega los puntos (-1000 + 500k, -1e9) para k = 0..4: quedan sobre la arista de abajo de la
// envolvente, asi que solo los dos de las puntas deben reportarse. Tambien repite uno de ellos.
// Recibe: P, los puntos (se modifica); generator, el generador aleatorio
// Regresa: nada
// Complejidad: O(n)
void addCollinearOnBottomEdge(std::vector<Pt> &P, std::mt19937 &generator) {
	for (int k = 0; k < COLLINEAR_POINTS; k++) {
		P.push_back({-1000LL + 500LL * k, BOTTOM_Y});
	}
	P.push_back({0LL, BOTTOM_Y});
	std::shuffle(P.begin(), P.end(), generator);
}

// Corre todas las comparaciones y reporta el resultado.
// Complejidad: O(SEEDS * (n log n + n h)) con n <= MAX_N + 6
int main() {
	int failures = 0;
	for (unsigned seed = 0; seed < SEEDS; seed++) {
		for (std::string d : {"square", "disk", "parabola"}) {
			int n = 1 + seed % MAX_N;
			std::vector<Pt> P = gen(d, n, seed);
			std::mt19937 generator(seed);
			if (seed % 3 == 1) {
				addDuplicates(P, generator);
			} else if (seed % 3 == 2) {
				addCollinearOnBottomEdge(P, generator);
			}
			std::vector<Pt> C = cgal_hull(P);
			if (graham(P) != C || jarvis(P) != C) {
				failures++;
				if (failures <= MAX_REPORTED) {
					std::cout << "mismatch: dist=" << d << " n=" << P.size() << " seed=" << seed << "\n";
				}
			}
		}
	}
	std::cout << (failures ? "FAILED: " : "OK: ") << failures << " mismatches\n";
	return 0;
}
