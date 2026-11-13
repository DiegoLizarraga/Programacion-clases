// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Part 4: Experiments, when does h matter?)
// Mide el tiempo de graham, jarvis, CGAL::convex_hull_2, CGAL::ch_graham_andrew y CGAL::ch_jarvis
// en tres distribuciones (square, disk, parabola) y varios tamanos n.
// Imprime CSV con las columnas dist,n,h,algo,ms,tests (tests solo para nuestro jarvis).
// Las variantes de Jarvis se saltan cuando n * h > 2e9 porque tardarian demasiado.
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#include "hull.hpp"
#include "gen.hpp"
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/convex_hull_2.h>
#include <CGAL/ch_graham_andrew.h>
#include <CGAL/ch_jarvis.h>
#include <chrono>
#include <iostream>
#include <string>
using K  = CGAL::Exact_predicates_inexact_constructions_kernel;
using P2 = K::Point_2;

const unsigned SEED = 2026;
const int MAX_PARABOLA_N = 60000;
const double MAX_JARVIS_WORK = 2.0e9;

// Mide cuanto tarda en correr f.
// Recibe: f, la funcion a medir
// Regresa: el tiempo en milisegundos
// Complejidad: la de f
template <class F> double time_ms(F f) {
	auto t0 = std::chrono::steady_clock::now();
	f();
	return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

// Imprime un renglon del CSV.
// Recibe: d, la distribucion; n, el numero de puntos; h, el tamano de la envolvente;
// algo, el nombre del algoritmo; ms, el tiempo; tests, el texto de la columna tests (puede ser vacio)
// Regresa: nada
// Complejidad: O(1)
void printRow(const std::string &d, int n, std::size_t h, const std::string &algo, double ms,
		const std::string &tests) {
	std::cout << d << "," << n << "," << h << "," << algo << "," << ms << "," << tests << "\n";
}

// Corre todos los experimentos.
// Complejidad: dominada por Jarvis, O(n h) con n * h <= 2e9 por corrida
int main() {
	std::cout << "dist,n,h,algo,ms,tests\n";
	for (std::string d : {"square", "disk", "parabola"}) {
		for (int n : {1000, 3000, 10000, 30000, 100000, 300000, 1000000}) {
			if (d != "parabola" || n <= MAX_PARABOLA_N) {
				std::vector<Pt> P = gen(d, n, SEED);
				std::vector<P2> in;
				for (const Pt &p : P) {
					in.emplace_back((double)p.x, (double)p.y);
				}
				std::size_t h = 0;
				double t = time_ms([&] { h = graham(P).size(); });
				printRow(d, n, h, "graham", t, "");

				bool runJarvis = (double)n * (double)h <= MAX_JARVIS_WORK;
				if (runJarvis) {
					long long tests = 0;
					t = time_ms([&] { jarvis(P, &tests); });
					printRow(d, n, h, "jarvis", t, std::to_string(tests));
				}

				std::vector<P2> outDefault;
				t = time_ms([&] { CGAL::convex_hull_2(in.begin(), in.end(), std::back_inserter(outDefault)); });
				printRow(d, n, h, "cgal_convex_hull_2", t, "");

				std::vector<P2> outAndrew;
				t = time_ms([&] { CGAL::ch_graham_andrew(in.begin(), in.end(), std::back_inserter(outAndrew)); });
				printRow(d, n, h, "cgal_graham_andrew", t, "");

				if (runJarvis) {
					std::vector<P2> outJarvis;
					t = time_ms([&] { CGAL::ch_jarvis(in.begin(), in.end(), std::back_inserter(outJarvis)); });
					printRow(d, n, h, "cgal_jarvis", t, "");
				}
			}
		}
	}
	return 0;
}
