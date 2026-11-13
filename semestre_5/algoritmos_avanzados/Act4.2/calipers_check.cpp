// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Report question 5b)
// 1) Valida diameter2 (rotating calipers sobre la envolvente de graham) contra la fuerza bruta
//    O(n^2) sobre todos los puntos, en 3000 entradas aleatorias (con repetidos y colineales).
// 2) Compara los tiempos de los dos metodos con n = 1e5 puntos uniformes en un cuadrado.
// Usa las funciones de app.cpp (CMake compila app.cpp aparte para este programa, ver CMakeLists.txt).
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#include "hull.hpp"
#include "gen.hpp"
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>

const unsigned SEEDS = 1000;
const int MAX_N = 300;
const int TIMING_N = 100000;
const unsigned TIMING_SEED = 2026;
const long long BOTTOM_Y = -1000000000LL;
const long long COLLINEAR_POINTS = 5;

// Definida en app.cpp: diametro al cuadrado con rotating calipers, O(h).
long long diameter2(const std::vector<Pt> &H, Pt &a, Pt &b);

// Diametro al cuadrado por fuerza bruta: revisa todas las parejas de puntos.
// Recibe: P, los puntos
// Regresa: la mayor distancia al cuadrado entre dos puntos de P
// Complejidad: O(n^2)
long long bruteDiameter2(const std::vector<Pt> &P) {
	long long best = 0;
	for (std::size_t i = 0; i < P.size(); i++) {
		for (std::size_t j = i + 1; j < P.size(); j++) {
			long long distance = dist2(P[i], P[j]);
			if (distance > best) {
				best = distance;
			}
		}
	}
	return best;
}

// Diametro al cuadrado con la envolvente (graham) y rotating calipers.
// Recibe: P, los puntos
// Regresa: la mayor distancia al cuadrado entre dos puntos de P
// Complejidad: O(n log n) por graham; los calipers son O(h)
long long hullDiameter2(const std::vector<Pt> &P) {
	Pt a{0, 0};
	Pt b{0, 0};
	return diameter2(graham(P), a, b);
}

// Agrega repetidos o puntos colineales sobre la arista de abajo, segun la semilla.
// Recibe: P, los puntos (se modifica); seed, la semilla de la prueba
// Regresa: nada
// Complejidad: O(n)
void addDegenerateCases(std::vector<Pt> &P, unsigned seed) {
	std::size_t originalSize = P.size();
	if (seed % 3 == 1) {
		for (std::size_t i = 0; i < originalSize; i += 2) {
			P.push_back(P[i]);
		}
	} else if (seed % 3 == 2) {
		for (long long k = 0; k < COLLINEAR_POINTS; k++) {
			P.push_back({-1000LL + 500LL * k, BOTTOM_Y});
		}
	}
}

// Mide cuanto tarda en correr f.
// Recibe: f, la funcion a medir
// Regresa: el tiempo en milisegundos
// Complejidad: la de f
template <class F> double timeMs(F f) {
	auto t0 = std::chrono::steady_clock::now();
	f();
	return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

// Corre la validacion y la comparacion de tiempos.
// Complejidad: O(TIMING_N^2) por la fuerza bruta de la segunda parte
int main() {
	int failures = 0;
	int tests = 0;
	for (unsigned seed = 0; seed < SEEDS; seed++) {
		for (std::string d : {"square", "disk", "parabola"}) {
			std::vector<Pt> P = gen(d, 1 + seed % MAX_N, seed);
			addDegenerateCases(P, seed);
			tests++;
			if (hullDiameter2(P) != bruteDiameter2(P)) {
				failures++;
			}
		}
	}
	std::cout << "validation: " << failures << " mismatches in " << tests << " random inputs\n";

	std::vector<Pt> P = gen("square", TIMING_N, TIMING_SEED);
	std::vector<Pt> H;
	long long fast = 0;
	long long slow = 0;
	Pt a{0, 0};
	Pt b{0, 0};
	double hullMs = timeMs([&] { H = graham(P); });
	double calipersMs = timeMs([&] { fast = diameter2(H, a, b); });
	double bruteMs = timeMs([&] { slow = bruteDiameter2(P); });
	std::cout << "n = " << TIMING_N << " (square), h = " << H.size() << "\n";
	std::cout << "graham: " << hullMs << " ms, rotating calipers: " << calipersMs << " ms, pipeline: "
			<< hullMs + calipersMs << " ms\n";
	std::cout << "brute force O(n^2): " << bruteMs << " ms\n";
	std::cout << "same diameter: " << (fast == slow ? "yes" : "no") << " (" << std::sqrt((double)fast) << ")\n";
	return 0;
}
