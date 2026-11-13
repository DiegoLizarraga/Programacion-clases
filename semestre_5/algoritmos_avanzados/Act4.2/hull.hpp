// Actividad 4.2 - Poligonos convexos aplicando geometria computacional
// (TC2038 Lab 4.3 - Convex Hulls in Practice)
// Declaraciones comunes: el punto con coordenadas enteras, la prueba de orientacion exacta
// y las dos envolventes convexas (Graham scan y Jarvis march).
// Convencion de salida de toda funcion de envolvente:
//   * solo puntos extremos (esquinas): sin puntos colineales a mitad de una arista y sin repetidos,
//   * en sentido antihorario,
//   * empezando en el punto mas bajo (menor y; si empatan, menor x),
//   * casos degenerados: 0 o 1 punto distinto -> esos puntos; todos colineales -> sus 2 extremos.
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 13/11/2026

#pragma once
#include <algorithm>
#include <vector>

struct Pt {
	long long x = 0;
	long long y = 0;
};

// Compara dos puntos coordenada por coordenada.
// Recibe: a y b, los puntos a comparar
// Regresa: true si son el mismo punto
// Complejidad: O(1)
inline bool operator==(const Pt &a, const Pt &b) {
	return a.x == b.x && a.y == b.y;
}

// Orden "mas bajo y luego mas a la izquierda": el primero en este orden es el punto inicial.
// Recibe: a y b, los puntos a comparar
// Regresa: true si a va antes que b (menor y; si empatan, menor x)
// Complejidad: O(1)
inline bool operator<(const Pt &a, const Pt &b) {
	return a.y < b.y || (a.y == b.y && a.x < b.x);
}

// Prueba de orientacion exacta: el signo del determinante de los vectores ab y ac.
// Con |x|, |y| <= 1e9 cada diferencia mide a lo mas 2e9, cada producto a lo mas 4e18 y el
// resultado a lo mas 8e18 < 2^63 - 1, asi que long long no se desborda.
// Recibe: a, b y c, los tres puntos del giro a -> b -> c
// Regresa: > 0 si es vuelta a la izquierda (antihorario), < 0 si es a la derecha, 0 si son colineales
// Complejidad: O(1)
inline long long orient(const Pt &a, const Pt &b, const Pt &c) {
	return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Distancia al cuadrado entre dos puntos (exacta, sin raiz).
// Recibe: a y b, los dos puntos
// Regresa: (a.x - b.x)^2 + (a.y - b.y)^2
// Complejidad: O(1)
inline long long dist2(const Pt &a, const Pt &b) {
	long long dx = a.x - b.x;
	long long dy = a.y - b.y;
	return dx * dx + dy * dy;
}

// Envolvente convexa con Graham scan (ver hull.cpp).
// Complejidad: O(n log n)
std::vector<Pt> graham(std::vector<Pt> P);

// Envolvente convexa con Jarvis march / gift wrapping (ver hull.cpp).
// Si tests no es nulo, ahi se guarda el numero de pruebas de orientacion que se hicieron.
// Complejidad: O(nh)
std::vector<Pt> jarvis(std::vector<Pt> P, long long *tests = nullptr);
