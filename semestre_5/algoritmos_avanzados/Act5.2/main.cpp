// Actividad 5.2 - Backtracking con poda: el problema de las N reinas
// Lee N y acomoda N reinas en un tablero de N x N sin que ninguna se pueda comer a otra.
// Va poniendo una reina por fila y se regresa (backtracking) cuando se atora. Para no perder
// tiempo poda: nunca prueba una casilla que ya esta atacada y, despues de poner cada reina,
// revisa que a todas las filas de abajo les quede lugar; si a alguna ya no, se regresa luego luego.
// Imprime el tablero con 1 donde va una reina y 0 en lo demas. Si no hay forma de acomodarlas
// imprime "Solution does not exist" y si N no sirve "Invalid input".
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 20/11/2026

// Pruebas (estan en tests/ y se corren con bash run_tests.sh):
// Funcionalidad 1, encontrar donde van las reinas:
// 1. caso01_n4_ejemplo: N = 4 -> el mismo tablero del ejemplo de la actividad
// 2. caso02_n8: N = 8 -> reinas en las columnas 0 4 7 5 2 6 1 3
// 3. caso03_n5: N = 5 -> reinas en las columnas 0 2 4 1 3
// 4. caso04_n6: N = 6 -> reinas en las columnas 1 3 5 0 2 4
// Funcionalidad 2, tableros extremos:
// 5. caso05_n1: N = 1 -> una sola reina, { 1}
// 6. caso06_n2_sin_solucion: N = 2 -> no se puede -> Solution does not exist
// 7. caso07_n3_sin_solucion: N = 3 -> no se puede -> Solution does not exist
// 8. caso08_n12: N = 12 -> tablero mas grande, sale al instante gracias a la poda
// Funcionalidad 3, leer N:
// 9. caso09_n0: N = 0 -> Invalid input
// 10. caso10_negativo: N = -4 -> Invalid input
// 11. caso11_vacio: archivo vacio -> Invalid input
// 12. caso12_texto: la entrada es "cuatro" -> Invalid input

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// fila que todavia no tiene reina
const int NO_QUEEN = -1;

const std::string NO_SOLUTION_MESSAGE = "Solution does not exist";
const std::string INVALID_MESSAGE = "Invalid input";

// El tablero: en que columna esta la reina de cada fila y que columnas y diagonales ya estan
// ocupadas, asi saber si una casilla esta atacada es inmediato.
// Las diagonales que bajan a la derecha tienen el mismo (fila - columna) y las que suben a
// la derecha el mismo (fila + columna); por eso hay 2N - 1 de cada una.
struct Board {
	int size = 0;
	std::vector<int> queenColumn;
	std::vector<bool> columnUsed;
	std::vector<bool> downDiagonalUsed;
	std::vector<bool> upDiagonalUsed;
};

// Arma un tablero vacio de N x N.
// Recibe: size, el tamano N del tablero
// Regresa: el tablero sin reinas
// Complejidad: O(N) en tiempo y espacio
Board createBoard(int size) {
	Board board;
	board.size = size;
	board.queenColumn = std::vector<int>(size, NO_QUEEN);
	board.columnUsed = std::vector<bool>(size, false);
	board.downDiagonalUsed = std::vector<bool>(2 * size - 1, false);
	board.upDiagonalUsed = std::vector<bool>(2 * size - 1, false);
	return board;
}

// Dice si se puede poner una reina en una casilla: que nadie use su columna ni sus diagonales.
// Recibe: board, el tablero; row y col, la casilla
// Regresa: true si la casilla no esta atacada
// Complejidad: O(1) en tiempo y espacio
bool isSafe(const Board &board, int row, int col) {
	bool columnFree = !board.columnUsed[col];
	bool downFree = !board.downDiagonalUsed[row - col + board.size - 1];
	bool upFree = !board.upDiagonalUsed[row + col];
	return columnFree && downFree && upFree;
}

// Pone una reina o la quita, marcando o desmarcando su columna y sus dos diagonales.
// Recibe: board, el tablero (se modifica); row y col, la casilla; placed, true para poner y
// false para quitar
// Regresa: nada
// Complejidad: O(1) en tiempo y espacio
void setQueen(Board &board, int row, int col, bool placed) {
	board.queenColumn[row] = placed ? col : NO_QUEEN;
	board.columnUsed[col] = placed;
	board.downDiagonalUsed[row - col + board.size - 1] = placed;
	board.upDiagonalUsed[row + col] = placed;
}

// Revisa si a una fila todavia le queda alguna casilla sin atacar.
// Recibe: board, el tablero; row, la fila a revisar
// Regresa: true si hay al menos una casilla libre en esa fila
// Complejidad: O(N) en tiempo y O(1) en espacio
bool rowHasFreeSquare(const Board &board, int row) {
	bool found = false;
	int col = 0;
	while (col < board.size && !found) {
		found = isSafe(board, row, col);
		col++;
	}
	return found;
}

// La poda fuerte (forward checking): despues de poner una reina revisa que a todas las filas
// de abajo les quede lugar. Si alguna ya se quedo sin casillas, por este camino ya no hay
// solucion y no tiene caso seguir bajando.
// Recibe: board, el tablero; nextRow, la primera fila que todavia no tiene reina
// Regresa: true si todas las filas que faltan tienen al menos una casilla libre
// Complejidad: O(N^2) en tiempo y O(1) en espacio
bool remainingRowsHaveSpace(const Board &board, int nextRow) {
	bool allHaveSpace = true;
	int row = nextRow;
	while (row < board.size && allHaveSpace) {
		allHaveSpace = rowHasFreeSquare(board, row);
		row++;
	}
	return allHaveSpace;
}

// Backtracking con poda (como el explore(N) de las 8 reinas): si ya hay reina en todas las
// filas es solucion; si no, prueba las columnas de la fila actual de izquierda a derecha,
// pero solo las que no estan atacadas. Pone la reina y, si a las filas de abajo todavia les
// queda lugar, sigue con la siguiente fila. Si por ahi no sale, quita la reina y prueba la
// siguiente columna. Si ninguna sirve regresa false.
// Recibe: board, el tablero con las reinas que ya se pusieron (se modifica); row, la fila
// donde va la siguiente reina
// Regresa: true si logro acomodar todas las reinas (quedan guardadas en board)
// Complejidad: O(N! * N^2) en tiempo en el peor caso: como no se repiten columnas hay a lo mas
// N! formas de llenar el tablero y en cada reina se hace la revision O(N^2); O(N) en espacio por
// los arreglos y la profundidad de la recursion. Con la poda casi todas las ramas se cortan
// muy arriba, por eso en la practica es mucho mas rapido
bool solveQueens(Board &board, int row) {
	bool found = row == board.size;
	int col = 0;
	while (col < board.size && !found) {
		if (isSafe(board, row, col)) {
			setQueen(board, row, col, true);
			if (remainingRowsHaveSpace(board, row + 1)) {
				found = solveQueens(board, row + 1);
			}
			if (!found) {
				setQueen(board, row, col, false);
			}
		}
		col++;
	}
	return found;
}

// Imprime el tablero como en el ejemplo: cada fila entre llaves, con 1 donde va una reina.
// Recibe: board, el tablero ya resuelto
// Regresa: nada
// Complejidad: O(N^2) en tiempo y O(1) en espacio
void printBoard(const Board &board) {
	for (int row = 0; row < board.size; row++) {
		std::cout << "{";
		for (int col = 0; col < board.size; col++) {
			if (col > 0) {
				std::cout << ", ";
			}
			std::cout << std::setw(2) << (board.queenColumn[row] == col ? 1 : 0);
		}
		std::cout << "}\n";
	}
}

// Lee N, busca donde van las reinas e imprime el tablero o el mensaje que toque.
// Regresa: 0
// Complejidad: la de solveQueens, O(N! * N^2) en tiempo y O(N) en espacio
int main() {
	int size = 0;
	std::cin >> size;
	if (size < 1) {
		std::cout << INVALID_MESSAGE << std::endl;
	} else {
		Board board = createBoard(size);
		if (solveQueens(board, 0)) {
			printBoard(board);
		} else {
			std::cout << NO_SOLUTION_MESSAGE << std::endl;
		}
	}
	return 0;
}
