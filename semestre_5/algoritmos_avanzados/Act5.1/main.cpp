// Actividad 5.1 - Backtracking: el recorrido del caballo (Knight's tour)
// Lee N y con backtracking busca un recorrido del caballo que empieza en la primera casilla
// (arriba a la izquierda) de un tablero vacio de N x N y pasa por todas las casillas una sola vez.
// Imprime el tablero con el numero de paso en que se visita cada casilla (el inicio es el 0).
// Si no hay recorrido imprime "Solution does not exist" y si N no es valido "Invalid input".
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 17/11/2026

// Pruebas (estan en tests/ y se corren con bash run_tests.sh):
// Funcionalidad 1, encontrar el recorrido:
// 1. caso01_n8_ejemplo: N = 8 -> el mismo tablero del ejemplo de la actividad
// 2. caso02_n5: N = 5 -> recorrido de 25 casillas
// 3. caso03_n6: N = 6 -> recorrido de 36 casillas
// 4. caso04_n7: N = 7 -> recorrido de 49 casillas
// Funcionalidad 2, tableros extremos:
// 5. caso05_n1: N = 1 -> solo el 0 (el caballo ya esta en la unica casilla)
// 6. caso06_n2_sin_solucion: N = 2 -> el caballo no se puede mover -> Solution does not exist
// 7. caso07_n3_sin_solucion: N = 3 -> el centro nunca se alcanza -> Solution does not exist
// 8. caso08_n4_sin_solucion: N = 4 -> no hay recorrido -> Solution does not exist
// Funcionalidad 3, leer N:
// 9. caso09_formato_n_igual: la entrada viene como "N = 8" -> igual que el caso 1
// 10. caso10_n0: N = 0 -> Invalid input
// 11. caso11_negativo: N = -5 -> Invalid input
// 12. caso12_vacio: archivo vacio -> Invalid input

#include <cctype>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// casilla que todavia no visita el caballo
const int EMPTY = -1;

// los 8 brincos en L del caballo, en este orden se prueban
const int MOVES = 8;
const int ROW_MOVES[MOVES] = {2, 1, -1, -2, -2, -1, 1, 2};
const int COL_MOVES[MOVES] = {1, 2, 2, 1, -1, -2, -2, -1};

const std::string NO_SOLUTION_MESSAGE = "Solution does not exist";
const std::string INVALID_MESSAGE = "Invalid input";

// Lee N. Se salta todo lo que no sea numero o signo menos, asi sirve tanto "8" como "N = 8".
// Regresa: N, o 0 si la entrada no trae ningun numero
// Complejidad: O(L) en tiempo y O(1) en espacio, L = caracteres de la entrada antes del numero
int readBoardSize() {
	int size = 0;
	while (std::cin.peek() != EOF && !std::isdigit(std::cin.peek()) && std::cin.peek() != '-') {
		std::cin.get();
	}
	std::cin >> size;
	return size;
}

// Dice si el caballo puede caer en una casilla: que este dentro del tablero y que no la haya visitado.
// Recibe: board, el tablero; row y col, la casilla a revisar
// Regresa: true si se puede mover ahi
// Complejidad: O(1) en tiempo y espacio
bool isValidMove(const std::vector<std::vector<int> > &board, int row, int col) {
	int size = board.size();
	bool insideBoard = row >= 0 && row < size && col >= 0 && col < size;
	return insideBoard && board[row][col] == EMPTY;
}

// Backtracking (como el explore(N) de las 8 reinas): si ya se visitaron todas las casillas es
// solucion; si no, prueba los 8 brincos desde la casilla actual, marca la casilla nueva con el
// numero de paso y sigue desde ahi. Si por ese camino no se llega a la solucion, la desmarca
// (regresa) y prueba el siguiente brinco. Si ningun brinco sirve regresa false.
// Recibe: board, el tablero con los pasos que ya se dieron (se modifica); row y col, donde esta
// el caballo; step, el numero del siguiente paso
// Regresa: true si encontro el recorrido completo (queda guardado en board)
// Complejidad: O(8^(N^2)) en tiempo en el peor caso, porque en cada uno de los N^2 pasos se pueden
// probar hasta 8 brincos; O(N^2) en espacio por el tablero y la profundidad de la recursion.
// En la practica N <= 8 sale al instante, pero desde N = 9 hay tantas ramas que ya no termina
// en un tiempo razonable
bool solveTour(std::vector<std::vector<int> > &board, int row, int col, int step) {
	int size = board.size();
	bool found = step == size * size;
	int move = 0;
	while (move < MOVES && !found) {
		int nextRow = row + ROW_MOVES[move];
		int nextCol = col + COL_MOVES[move];
		if (isValidMove(board, nextRow, nextCol)) {
			board[nextRow][nextCol] = step;
			found = solveTour(board, nextRow, nextCol, step + 1);
			if (!found) {
				board[nextRow][nextCol] = EMPTY;
			}
		}
		move++;
	}
	return found;
}

// Pone al caballo en la primera casilla (paso 0) y busca el recorrido desde ahi.
// Recibe: board, el tablero vacio de N x N (se llena con el recorrido)
// Regresa: true si existe el recorrido
// Complejidad: la de solveTour, O(8^(N^2)) en tiempo y O(N^2) en espacio
bool findKnightTour(std::vector<std::vector<int> > &board) {
	board[0][0] = 0;
	return solveTour(board, 0, 0, 1);
}

// Cuenta cuantos digitos tiene un numero, para que las columnas salgan alineadas.
// Recibe: value, el numero (0 o positivo)
// Regresa: cuantos digitos tiene
// Complejidad: O(log10 value) en tiempo y O(1) en espacio
int countDigits(int value) {
	int digits = 1;
	while (value >= 10) {
		value /= 10;
		digits++;
	}
	return digits;
}

// Imprime el tablero renglon por renglon con los numeros alineados a la derecha.
// Recibe: board, el tablero con el recorrido
// Regresa: nada
// Complejidad: O(N^2) en tiempo y O(1) en espacio
void printBoard(const std::vector<std::vector<int> > &board) {
	int size = board.size();
	int width = countDigits(size * size - 1);
	for (int row = 0; row < size; row++) {
		for (int col = 0; col < size; col++) {
			if (col > 0) {
				std::cout << "  ";
			}
			std::cout << std::setw(width) << board[row][col];
		}
		std::cout << "\n";
	}
}

// Lee N, busca el recorrido e imprime el tablero o el mensaje que toque.
// Regresa: 0
// Complejidad: O(8^(N^2)) en tiempo por solveTour y O(N^2) en espacio
int main() {
	int size = readBoardSize();
	if (size < 1) {
		std::cout << INVALID_MESSAGE << std::endl;
	} else {
		std::vector<std::vector<int> > board(size, std::vector<int>(size, EMPTY));
		if (findKnightTour(board)) {
			printBoard(board);
		} else {
			std::cout << NO_SOLUTION_MESSAGE << std::endl;
		}
	}
	return 0;
}
