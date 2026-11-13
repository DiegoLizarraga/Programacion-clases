// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Part 5: Application, fencing an orchard)
// Lee los arboles de una huerta (n y luego n renglones "x y" enteros), calcula su envolvente
// convexa con Graham scan e imprime con 3 decimales: el numero de vertices h, el perimetro
// (la cerca mas corta), el area que encierra y el diametro (los dos arboles mas lejanos).
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#include "hull.hpp"
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

// Doble del area de la envolvente con la formula del agujeta (shoelace):
// 2A = suma de (x_i * y_(i+1) - x_(i+1) * y_i), exacta con enteros.
// Con |x|, |y| <= 1e9 el area es a lo mas (2e9)^2 = 4e18, asi que 2A <= 8e18 cabe en long long.
// Recibe: H, los vertices de la envolvente en sentido antihorario
// Regresa: el doble del area (0 si hay menos de 3 vertices)
// Complejidad: O(h)
long long twice_area(const std::vector<Pt> &H) {
	long long total = 0;
	std::size_t h = H.size();
	for (std::size_t i = 0; i < h; i++) {
		const Pt &current = H[i];
		const Pt &next = H[(i + 1) % h];
		total += current.x * next.y - next.x * current.y;
	}
	return total;
}

// Perimetro de la envolvente: la suma de las longitudes de sus aristas (la ultima regresa al inicio).
// Recibe: H, los vertices de la envolvente en orden
// Regresa: el perimetro (0 con un solo punto; el doble del segmento si son 2 puntos)
// Complejidad: O(h)
double perimeter(const std::vector<Pt> &H) {
	double total = 0.0;
	std::size_t h = H.size();
	for (std::size_t i = 0; i < h; i++) {
		total += std::sqrt((double)dist2(H[i], H[(i + 1) % h]));
	}
	return total;
}

// Si p y q estan mas lejos que la mejor pareja encontrada, la reemplaza.
// Recibe: p y q, la pareja candidata; best, la mejor distancia al cuadrado (se modifica);
// a y b, la mejor pareja (se modifican)
// Regresa: nada
// Complejidad: O(1)
void updateFarthest(const Pt &p, const Pt &q, long long &best, Pt &a, Pt &b) {
	long long distance = dist2(p, q);
	if (distance > best) {
		best = distance;
		a = p;
		b = q;
	}
}

// Diametro al cuadrado con rotating calipers: para cada arista (H_i, H_(i+1)) avanza un segundo
// apuntador j mientras la distancia de H_(j+1) a esa arista (orient(H_i, H_(i+1), H_(j+1))) siga
// creciendo; la pareja mas lejana esta entre (H_i, H_j) y (H_(i+1), H_j). El apuntador j le da
// una sola vuelta a la envolvente.
// Recibe: H, los vertices de la envolvente en sentido antihorario y sin colineales;
// a y b, donde se guarda la pareja mas lejana
// Regresa: la distancia al cuadrado entre a y b (0 si hay menos de 2 vertices)
// Complejidad: O(h)
long long diameter2(const std::vector<Pt> &H, Pt &a, Pt &b) {
	long long best = 0;
	std::size_t h = H.size();
	if (h > 0) {
		a = H[0];
		b = H[0];
		std::size_t j = 1 % h;
		for (std::size_t i = 0; i < h; i++) {
			std::size_t next = (i + 1) % h;
			while (orient(H[i], H[next], H[(j + 1) % h]) > orient(H[i], H[next], H[j])) {
				j = (j + 1) % h;
			}
			updateFarthest(H[i], H[j], best, a, b);
			updateFarthest(H[next], H[j], best, a, b);
		}
	}
	return best;
}

// Lee los arboles, calcula la envolvente y escribe los resultados.
// Complejidad: O(n log n) por Graham scan; lo demas es O(h)
int main() {
	int n = 0;
	std::cin >> n;
	std::vector<Pt> P(n);
	for (Pt &p : P) {
		std::cin >> p.x >> p.y;
	}
	std::vector<Pt> H = graham(P);
	Pt a{0, 0};
	Pt b{0, 0};
	long long d2 = diameter2(H, a, b);
	std::cout << std::fixed << std::setprecision(3)
			<< "h = " << H.size() << "\nperimeter = " << perimeter(H)
			<< "\narea = " << twice_area(H) / 2.0 << "\ndiameter = " << std::sqrt((double)d2)
			<< " between (" << a.x << ", " << a.y << ") and (" << b.x << ", " << b.y << ")\n";
	return 0;
}
