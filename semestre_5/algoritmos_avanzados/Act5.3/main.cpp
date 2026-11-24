// Actividad 5.3 - Implementacion de A*: el bot en el laberinto
// Lee un laberinto de N x N (1 = se puede pasar, 0 = bloqueado). El bot sale de la casilla
// [0][0] y tiene que llegar a la [N-1][N-1] moviendose arriba (U), abajo (D), izquierda (L) o
// derecha (R). Con A* (f = g + h, donde h es la distancia Manhattan a la meta) se saca cuantos
// pasos tiene el camino mas corto y luego se imprimen todos los caminos de ese largo, uno por
// renglon y en orden alfabetico. Si no hay camino imprime -1 y si la entrada no sirve "Invalid input".
// La entrada puede venir como en el ejemplo (N = 4 y m[][] = {{1, 0, ...}}) o solo con los numeros.
// Autores: Diego Martin Lizarraga Sanchez - A01647334
//          Victor Andre Velazquez Salcido - A01647326
// Fecha: 24/11/2026

// Pruebas (estan en tests/ y se corren con bash run_tests.sh):
// Funcionalidad 1, encontrar los caminos mas cortos con A*:
// 1. caso01_ejemplo: el laberinto del ejemplo, escrito igual que en la actividad -> DDRDRR y DRDDRR
// 2. caso02_serpiente: 5 x 5 con un solo camino que se tiene que regresar a la izquierda (L)
// 3. caso03_con_subidas: 6 x 6 con un solo camino que tiene que subir (U) para darle la vuelta a una pared
// 4. caso04_varios_caminos: 3 x 3 todo libre -> los 6 caminos de 4 pasos (los mas largos no salen)
// Funcionalidad 2, cuando no hay camino o el laberinto es extremo:
// 5. caso05_n1: N = 1 y la casilla libre -> el bot ya esta en la meta, sale un renglon vacio
// 6. caso06_inicio_bloqueado: la casilla [0][0] es 0 -> -1
// 7. caso07_meta_bloqueada: la casilla [N-1][N-1] es 0 -> -1
// 8. caso08_sin_camino: hay una pared que separa el inicio de la meta -> -1
// Funcionalidad 3, leer la entrada:
// 9. caso09_solo_numeros: el ejemplo pero solo con numeros -> igual que el caso 1
// 10. caso10_n0: N = 0 -> Invalid input
// 11. caso11_faltan_valores: N = 3 pero vienen menos de 9 casillas -> Invalid input
// 12. caso12_valor_invalido: una casilla vale 2 -> Invalid input

#include <cctype>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

typedef std::vector<std::vector<int> > IntGrid;
typedef std::vector<std::vector<bool> > BoolGrid;

const int OPEN = 1;
const int BLOCKED = 0;

// marca para "todavia no se llega a esta casilla" y para "no hay camino"
const int UNREACHED = -1;
const int NO_PATH = -1;

// los 4 movimientos en orden alfabetico (D, L, R, U), asi los caminos salen ordenados
const int MOVES = 4;
const int ROW_MOVES[MOVES] = {1, 0, 0, -1};
const int COL_MOVES[MOVES] = {0, -1, 1, 0};
const char MOVE_LETTERS[MOVES] = {'D', 'L', 'R', 'U'};

const std::string NO_PATH_MESSAGE = "-1";
const std::string INVALID_MESSAGE = "Invalid input";

// Un nodo de la frontera de A*: la casilla, lo que cuesta llegar ahi (g) y f = g + h.
struct SearchNode {
	int row = 0;
	int col = 0;
	int g = 0;
	int f = 0;
};

// Para que la priority_queue saque primero el nodo con la f mas chica.
struct SearchNodeComparator {
	// Recibe: first y second, los nodos a comparar
	// Regresa: true si first debe salir despues que second (tiene f mas grande)
	// Complejidad: O(1)
	bool operator()(const SearchNode &first, const SearchNode &second) const {
		return first.f > second.f;
	}
};

// Una casilla del laberinto.
struct Cell {
	int row = 0;
	int col = 0;
};

// Un paso del camino que se va armando al imprimir: la casilla y cual movimiento toca probar despues.
struct PathStep {
	int row = 0;
	int col = 0;
	int nextMove = 0;
};

// Lee el siguiente numero de la entrada, saltandose todo lo que no sea numero
// (asi sirven "N = 4", las llaves y las comas del ejemplo).
// Recibe: value, donde se guarda el numero
// Regresa: true si si habia un numero
// Complejidad: O(L) en tiempo, L = caracteres que se salta, y O(1) en espacio
bool readNextNumber(int &value) {
	while (std::cin.peek() != EOF && !std::isdigit(std::cin.peek()) && std::cin.peek() != '-') {
		std::cin.get();
	}
	return static_cast<bool>(std::cin >> value);
}

// Lee las N x N casillas del laberinto. Solo se aceptan 0 y 1.
// Recibe: size, el tamano N; maze, donde se guarda el laberinto
// Regresa: true si vinieron todas las casillas y todas son 0 o 1
// Complejidad: O(N^2 + L) en tiempo y O(N^2) en espacio
bool readMaze(int size, IntGrid &maze) {
	bool valid = true;
	maze.assign(size, std::vector<int>(size, BLOCKED));
	int cell = 0;
	while (cell < size * size && valid) {
		int value = 0;
		valid = readNextNumber(value) && (value == OPEN || value == BLOCKED);
		maze[cell / size][cell % size] = value;
		cell++;
	}
	return valid;
}

// La heuristica h: distancia Manhattan de una casilla a la meta. Nunca se pasa de lo que
// de verdad falta caminar (es admisible) y en cada paso baja a lo mas 1 (es consistente).
// Recibe: row y col, la casilla; size, el tamano N
// Regresa: cuantos pasos faltarian si no hubiera paredes
// Complejidad: O(1)
int h(int row, int col, int size) {
	return size - 1 - row + size - 1 - col;
}

// Dice si el bot puede pararse en una casilla: que este dentro del laberinto y que sea 1.
// Recibe: maze, el laberinto; row y col, la casilla
// Regresa: true si la casilla esta libre
// Complejidad: O(1)
bool isOpen(const IntGrid &maze, int row, int col) {
	int size = maze.size();
	bool inside = row >= 0 && row < size && col >= 0 && col < size;
	return inside && maze[row][col] == OPEN;
}

// A*: la frontera es una cola de prioridad ordenada por f = g + h. Saca siempre el nodo con la f
// mas chica, lo cierra y mete a sus vecinos libres cuando encuentra una forma mas barata de llegar.
// La meta se revisa al SACAR el nodo (no al meterlo), asi el primer costo con el que sale la meta
// es el del camino mas corto (C*). Como queremos TODOS los caminos mas cortos, despues de eso sigue
// sacando los nodos que todavia tienen f = C* (los empates), porque esos tambien pueden estar en un
// camino de C* pasos. Como h es consistente, cuando un nodo se cierra su g ya es la buena.
// Si un nodo sale con una g que ya no es la mejor, nomas se ignora.
// Recibe: maze, el laberinto; g, lo que cuesta llegar a cada casilla (se llena); closed, las
// casillas que ya se sacaron de la frontera (se llena)
// Regresa: C*, los pasos del camino mas corto, o NO_PATH si no se puede llegar
// Complejidad: O(N^2 log N) en tiempo, porque cada casilla entra a la cola a lo mas 4 veces y cada
// operacion de la cola cuesta O(log N^2); O(N^2) en espacio por g, closed y la cola
int aStarShortestLength(const IntGrid &maze, IntGrid &g, BoolGrid &closed) {
	int size = maze.size();
	std::priority_queue<SearchNode, std::vector<SearchNode>, SearchNodeComparator> frontier;
	int shortestLength = NO_PATH;
	if (isOpen(maze, 0, 0) && isOpen(maze, size - 1, size - 1)) {
		SearchNode start;
		start.f = h(0, 0, size);
		g[0][0] = 0;
		frontier.push(start);
	}
	bool keepSearching = !frontier.empty();
	while (keepSearching) {
		SearchNode current = frontier.top();
		frontier.pop();
		if (!closed[current.row][current.col] && current.g == g[current.row][current.col]) {
			closed[current.row][current.col] = true;
			if (current.row == size - 1 && current.col == size - 1 && shortestLength == NO_PATH) {
				shortestLength = current.g;
			}
			for (int move = 0; move < MOVES; move++) {
				SearchNode next;
				next.row = current.row + ROW_MOVES[move];
				next.col = current.col + COL_MOVES[move];
				next.g = current.g + 1;
				if (isOpen(maze, next.row, next.col) && !closed[next.row][next.col]) {
					int knownG = g[next.row][next.col];
					if (knownG == UNREACHED || next.g < knownG) {
						g[next.row][next.col] = next.g;
						next.f = next.g + h(next.row, next.col, size);
						frontier.push(next);
					}
				}
			}
		}
		keepSearching = !frontier.empty() && (shortestLength == NO_PATH || frontier.top().f <= shortestLength);
	}
	return shortestLength;
}

// Marca las casillas que estan en algun camino mas corto. Empieza en la meta y se va para atras:
// una vecina ya cerrada cuya g es uno menos tambien esta en un camino de C* pasos. Usa una pila
// (DFS) en vez de recursion para que no se acabe la memoria con caminos larguisimos.
// Recibe: maze, el laberinto; g y closed, lo que dejo A*; onShortestPath, donde se marcan (se llena)
// Regresa: nada
// Complejidad: O(N^2) en tiempo y espacio, cada casilla se marca y se revisa una sola vez
void markShortestPathCells(const IntGrid &maze, const IntGrid &g, const BoolGrid &closed, BoolGrid &onShortestPath) {
	int size = maze.size();
	std::vector<Cell> pending(1);
	pending[0].row = size - 1;
	pending[0].col = size - 1;
	onShortestPath[size - 1][size - 1] = true;
	while (!pending.empty()) {
		Cell current = pending.back();
		pending.pop_back();
		for (int move = 0; move < MOVES; move++) {
			Cell previous;
			previous.row = current.row + ROW_MOVES[move];
			previous.col = current.col + COL_MOVES[move];
			bool isOnPath = isOpen(maze, previous.row, previous.col) && closed[previous.row][previous.col]
					&& g[previous.row][previous.col] == g[current.row][current.col] - 1;
			if (isOnPath && !onShortestPath[previous.row][previous.col]) {
				onShortestPath[previous.row][previous.col] = true;
				pending.push_back(previous);
			}
		}
	}
}

// Imprime todos los caminos mas cortos, uno por renglon. Es un DFS con pila: desde el inicio solo
// avanza a casillas marcadas cuya g es uno mas, asi cada rama llega a la meta y no hay que
// regresarse de callejones. Prueba los movimientos en orden D, L, R, U y por eso los caminos
// salen en orden alfabetico. Cuando ya probo los 4 movimientos de un paso, lo saca de la pila
// y borra su letra (backtracking).
// Recibe: maze, el laberinto; g, lo que dejo A*; onShortestPath, las casillas marcadas
// Regresa: nada, imprime los caminos
// Complejidad: O(P * C*) en tiempo para P caminos de C* pasos (puede ser muchisimo si hay
// muchos caminos del mismo largo, pero no se pierde tiempo en ramas que no sirven);
// O(C*) en espacio por la pila y el camino, con C* a lo mas N^2
void printShortestPaths(const IntGrid &maze, const IntGrid &g, const BoolGrid &onShortestPath) {
	int size = maze.size();
	std::vector<PathStep> steps(1);
	std::string path = "";
	while (!steps.empty()) {
		PathStep &current = steps.back();
		bool atGoal = current.row == size - 1 && current.col == size - 1;
		if (atGoal) {
			std::cout << path << "\n";
		}
		if (atGoal || current.nextMove == MOVES) {
			steps.pop_back();
			if (!path.empty()) {
				path.erase(path.size() - 1);
			}
		} else {
			int move = current.nextMove;
			current.nextMove++;
			PathStep next;
			next.row = current.row + ROW_MOVES[move];
			next.col = current.col + COL_MOVES[move];
			bool canStep = isOpen(maze, next.row, next.col) && onShortestPath[next.row][next.col]
					&& g[next.row][next.col] == g[current.row][current.col] + 1;
			if (canStep) {
				path.push_back(MOVE_LETTERS[move]);
				steps.push_back(next);
			}
		}
	}
}

// Lee el laberinto, corre A* e imprime los caminos mas cortos o el mensaje que toque.
// Regresa: 0
// Complejidad: O(N^2 log N) por A* mas O(P * C*) por imprimir los P caminos; O(N^2) en espacio
int main() {
	int size = 0;
	IntGrid maze;
	bool validInput = readNextNumber(size) && size >= 1 && readMaze(size, maze);
	if (!validInput) {
		std::cout << INVALID_MESSAGE << std::endl;
	} else {
		IntGrid g(size, std::vector<int>(size, UNREACHED));
		BoolGrid closed(size, std::vector<bool>(size, false));
		int shortestLength = aStarShortestLength(maze, g, closed);
		if (shortestLength == NO_PATH) {
			std::cout << NO_PATH_MESSAGE << std::endl;
		} else {
			BoolGrid onShortestPath(size, std::vector<bool>(size, false));
			markShortestPathCells(maze, g, closed, onShortestPath);
			printShortestPaths(maze, g, onShortestPath);
		}
	}
	return 0;
}
