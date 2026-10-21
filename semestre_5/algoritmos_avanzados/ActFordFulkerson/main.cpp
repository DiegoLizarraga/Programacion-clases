/*
 * Actividad - Implementación de Ford-Fulkerson (flujo máximo).
 * main.cpp: lee una red de flujo en formato DIMACS de la entrada estándar (por ejemplo,
 * ./a.out < maxflow.dimacs) y calcula su flujo máximo con el método de Ford-Fulkerson
 * de la presentación 21: mientras exista un camino aumentante de s a t en la red residual,
 * se aumenta el flujo por ese camino en su capacidad residual. Los caminos se buscan con
 * BFS: cada búsqueda arma el árbol de BFS desde la fuente y aprovecha todos los caminos
 * aumentantes que ese árbol forma hacia el sumidero.
 * En las complejidades, V es el número de nodos, E el número de arcos, d el número de
 * arcos del sumidero, L el tamaño de la entrada y |f*| el valor del flujo máximo.
 * Autor: Diego Martin Lizarraga Sanchez - A01647334
 * Fecha: 20/10/2026
 */

/*
 * Casos de prueba: las entradas están en tests/inputs y la salida esperada en
 * tests/expected; se corren todos con bash run_tests.sh.
 * 1. caso01_ejemplo_actividad.dimacs: el ejemplo del enunciado -> 15.
 * 2. caso02_small_instance.dimacs: small_instance.dimacs, la red de la presentación 21
 *    (CLRS, Vancouver-Winnipeg); su línea "p" dice 9 arcos pero trae 10 -> 23.
 * 3. caso03_sumidero_inalcanzable.dimacs: caso extremo, ningún arco llega a t -> 0.
 * 4. caso04_antiparalelos_y_directo.dimacs: arco directo de s a t y arcos en los dos
 *    sentidos entre dos nodos -> 15.
 * 5. caso05_entrada_invalida.dimacs: falta el sumidero -> "Invalid input".
 * Con maxflow.dimacs (215504 nodos y 1483884 arcos) el flujo máximo es 799999; se comprobó
 * con un corte de la misma capacidad (teorema de flujo máximo y corte mínimo).
 */

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

/*
 * Arco de la red residual: nodo de origen, nodo de destino, capacidad c y flujo f. Cada
 * arco del archivo se guarda en la posición 2k y su arco inverso (capacidad 0) en la
 * 2k + 1; así la capacidad residual de los dos es c_f = c - f.
 */
struct Arc {
	std::size_t from = 0;
	std::size_t to = 0;
	long long capacity = 0;
	long long flow = 0;
};

/* Red de flujo: arcos, arcos que salen de cada nodo (nodos 1 a V), fuente s y sumidero t. */
struct FlowNetwork {
	std::vector<Arc> arcs = {};
	std::vector<std::vector<std::size_t>> outgoing = {};
	std::size_t source = 0;
	std::size_t sink = 0;
};

/*
 * Indica si un número de nodo leído del archivo existe en la red (los nodos van de 1 a V).
 * @param network red de flujo
 * @param node número de nodo leído
 * @return true si 1 <= node <= V
 * Complejidad: O(1) en tiempo y espacio.
 */
bool isValidNode(const FlowNetwork &network, long long node) {
	return node >= 1 && static_cast<std::size_t>(node) < network.outgoing.size();
}

/*
 * Agrega un arco del archivo y su arco inverso (capacidad 0), que sirve para regresar
 * flujo en la red residual.
 * @param network red de flujo donde se agregan los arcos
 * @param from nodo de origen
 * @param to nodo de destino
 * @param capacity capacidad del arco
 * @return nada (agrega los dos arcos a la red)
 * Complejidad: O(1) amortizado en tiempo y espacio.
 */
void addArc(FlowNetwork &network, std::size_t from, std::size_t to, long long capacity) {
	Arc forwardArc = Arc();
	Arc reverseArc = Arc();
	forwardArc.from = from;
	forwardArc.to = to;
	forwardArc.capacity = capacity;
	reverseArc.from = to;
	reverseArc.to = from;
	network.outgoing[from].push_back(network.arcs.size());
	network.arcs.push_back(forwardArc);
	network.outgoing[to].push_back(network.arcs.size());
	network.arcs.push_back(reverseArc);
}

/*
 * Lee la red en formato DIMACS: líneas "c" (comentarios), "p max V E" (problema),
 * "n ID s" y "n ID t" (fuente y sumidero) y "a ORIGEN DESTINO CAPACIDAD" (arcos). Se leen
 * todas las líneas "a" del archivo, aunque no coincidan con el E de la línea "p".
 * @param network aquí se guarda la red leída
 * @return true si la red es válida: tiene línea "p", fuente y sumidero distintos y todos
 * los arcos usan nodos existentes con capacidad no negativa
 * Complejidad: O(L) en tiempo y O(V + E) en espacio.
 */
bool readNetwork(FlowNetwork &network) {
	std::string designator = "";
	std::string text = "";
	long long nodeCount = 0;
	long long arcCount = 0;
	long long first = 0;
	long long second = 0;
	long long capacity = 0;
	bool validInput = true;
	bool problemFound = false;
	while (std::cin >> designator) {
		if (designator == "p" && std::cin >> text >> nodeCount >> arcCount && text == "max" && nodeCount > 0 && arcCount >= 0) {
			network.outgoing.assign(static_cast<std::size_t>(nodeCount) + 1, std::vector<std::size_t>());
			network.arcs.reserve(2 * static_cast<std::size_t>(arcCount));
			problemFound = true;
		} else if (designator == "n" && std::cin >> first >> text && isValidNode(network, first) && (text == "s" || text == "t")) {
			if (text == "s") {
				network.source = static_cast<std::size_t>(first);
			} else {
				network.sink = static_cast<std::size_t>(first);
			}
		} else if (designator == "a" && std::cin >> first >> second >> capacity && isValidNode(network, first) && isValidNode(network, second) && capacity >= 0) {
			addArc(network, static_cast<std::size_t>(first), static_cast<std::size_t>(second), capacity);
		} else if (designator == "c") {
			std::getline(std::cin, text);
		} else {
			validInput = false;
			std::getline(std::cin, text);
		}
	}
	return validInput && problemFound && network.source != 0 && network.sink != 0 && network.source != network.sink;
}

/*
 * Capacidad residual de un arco de la red residual: c_f = c - f.
 * @param arc arco de la red residual
 * @return cuánto flujo más puede pasar por el arco
 * Complejidad: O(1) en tiempo y espacio.
 */
long long residualCapacity(const Arc &arc) {
	return arc.capacity - arc.flow;
}

/*
 * Regresa la posición del arco inverso: los arcos se guardan en parejas (2k, 2k + 1).
 * @param arcIndex posición de un arco
 * @return posición de su arco inverso
 * Complejidad: O(1) en tiempo y espacio.
 */
std::size_t reverseArcIndex(std::size_t arcIndex) {
	return arcIndex % 2 == 0 ? arcIndex + 1 : arcIndex - 1;
}

/*
 * BFS desde la fuente en la red residual G_f: solo se avanza por arcos con capacidad
 * residual mayor que 0 y no se entra al sumidero. Arma el árbol de BFS guardando el arco
 * por el que se llegó a cada nodo (π). La cola de BFS se guarda en un arreglo: se agrega
 * al final y se saca del frente avanzando un índice.
 * @param network red de flujo
 * @param parentArc aquí se guarda, para cada nodo alcanzado, el arco por el que se llegó (π)
 * @return reached, donde reached[v] es true si v es alcanzable desde la fuente
 * Complejidad: O(V + E) en tiempo y O(V) en espacio.
 */
std::vector<bool> buildResidualTree(const FlowNetwork &network, std::vector<std::size_t> &parentArc) {
	std::vector<bool> reached(network.outgoing.size(), false);
	std::vector<std::size_t> pendingNodes(1, network.source);
	std::size_t front = 0;
	reached[network.source] = true;
	while (front < pendingNodes.size()) {
		std::size_t node = pendingNodes[front];
		front++;
		for (std::size_t position = 0; position < network.outgoing[node].size(); position++) {
			std::size_t arcIndex = network.outgoing[node][position];
			const Arc &arc = network.arcs[arcIndex];
			if (arc.to != network.sink && !reached[arc.to] && residualCapacity(arc) > 0) {
				reached[arc.to] = true;
				parentArc[arc.to] = arcIndex;
				pendingNodes.push_back(arc.to);
			}
		}
	}
	return reached;
}

/*
 * Capacidad residual del camino aumentante p = s -> ... -> v -> t formado por el camino
 * del árbol de BFS hasta v y el arco final (v, t): c_f(p) = mín{c_f(u, w) : (u, w) en p}.
 * @param network red de flujo
 * @param parentArc arco por el que se llegó a cada nodo en el árbol de BFS (π)
 * @param lastArcIndex arco (v, t) con el que el camino llega al sumidero
 * @return capacidad residual del camino (0 si algún arco ya está saturado)
 * Complejidad: O(V) en tiempo y O(1) en espacio.
 */
long long pathResidualCapacity(const FlowNetwork &network, const std::vector<std::size_t> &parentArc, std::size_t lastArcIndex) {
	long long minimumCapacity = residualCapacity(network.arcs[lastArcIndex]);
	std::size_t node = network.arcs[lastArcIndex].from;
	while (node != network.source) {
		const Arc &arc = network.arcs[parentArc[node]];
		if (residualCapacity(arc) < minimumCapacity) {
			minimumCapacity = residualCapacity(arc);
		}
		node = arc.from;
	}
	return minimumCapacity;
}

/*
 * Aumenta el flujo a lo largo del camino p = s -> ... -> v -> t: para cada arco (u, w) del
 * camino, (u, w).f = (u, w).f + c_f(p) y (w, u).f = (w, u).f - c_f(p) en su arco inverso.
 * @param network red de flujo; aquí se actualizan los flujos
 * @param parentArc arco por el que se llegó a cada nodo en el árbol de BFS (π)
 * @param lastArcIndex arco (v, t) con el que el camino llega al sumidero
 * @param pathCapacity capacidad residual c_f(p) del camino
 * @return nada (actualiza los flujos de la red)
 * Complejidad: O(V) en tiempo y O(1) en espacio.
 */
void augmentFlow(FlowNetwork &network, const std::vector<std::size_t> &parentArc, std::size_t lastArcIndex, long long pathCapacity) {
	std::size_t arcIndex = lastArcIndex;
	bool pathFinished = false;
	while (!pathFinished) {
		network.arcs[arcIndex].flow += pathCapacity;
		network.arcs[reverseArcIndex(arcIndex)].flow -= pathCapacity;
		pathFinished = network.arcs[arcIndex].from == network.source;
		if (!pathFinished) {
			arcIndex = parentArc[network.arcs[arcIndex].from];
		}
	}
}

/*
 * Aprovecha el árbol de BFS: cada arco (v, t) con capacidad residual hacia el sumidero
 * desde un nodo v alcanzado forma un camino aumentante. Antes de usar cada camino se
 * recalcula su c_f(p), porque los aumentos anteriores pueden haber saturado algún arco del
 * árbol; si quedó en 0, ese camino ya no es aumentante y se omite.
 * @param network red de flujo; aquí se actualizan los flujos
 * @param parentArc arco por el que se llegó a cada nodo en el árbol de BFS (π)
 * @param reached reached[v] es true si v quedó en el árbol de BFS
 * @return flujo agregado con todos los caminos (0 si no hubo camino aumentante)
 * Complejidad: O(V d) en tiempo (d caminos de a lo más V arcos) y O(1) en espacio.
 */
long long augmentTreePaths(FlowNetwork &network, const std::vector<std::size_t> &parentArc, const std::vector<bool> &reached) {
	long long addedFlow = 0;
	const std::vector<std::size_t> &sinkArcs = network.outgoing[network.sink];
	for (std::size_t position = 0; position < sinkArcs.size(); position++) {
		std::size_t lastArcIndex = reverseArcIndex(sinkArcs[position]);
		if (reached[network.arcs[lastArcIndex].from]) {
			long long pathCapacity = pathResidualCapacity(network, parentArc, lastArcIndex);
			if (pathCapacity > 0) {
				augmentFlow(network, parentArc, lastArcIndex, pathCapacity);
				addedFlow += pathCapacity;
			}
		}
	}
	return addedFlow;
}

/*
 * Ford-Fulkerson (presentación 21): el flujo empieza en 0 en todos los arcos y, mientras
 * exista un camino aumentante de s a t en la red residual, se aumenta el flujo por él.
 * Cada vuelta hace un BFS y usa todos los caminos aumentantes de su árbol; termina cuando
 * una vuelta ya no encuentra ninguno, es decir, cuando t no es alcanzable desde s.
 * @param network red de flujo con todos los flujos en 0
 * @return valor del flujo máximo |f*|
 * Complejidad: O(|f*| (E + V d)) en tiempo, porque hay a lo más |f*| vueltas (con
 * capacidades enteras cada una aumenta el flujo en al menos 1) y cada vuelta cuesta O(E)
 * del BFS más O(V d) de los caminos; O(V) en espacio adicional.
 */
long long fordFulkerson(FlowNetwork &network) {
	std::vector<std::size_t> parentArc(network.outgoing.size(), 0);
	long long maximumFlow = 0;
	bool pathFound = true;
	while (pathFound) {
		std::vector<bool> reached = buildResidualTree(network, parentArc);
		long long addedFlow = augmentTreePaths(network, parentArc, reached);
		maximumFlow += addedFlow;
		pathFound = addedFlow > 0;
	}
	return maximumFlow;
}

/*
 * Lee la red, calcula su flujo máximo e imprime el resultado.
 * @return 0 al terminar
 * Complejidad: O(L + |f*| (E + V d)) en tiempo y O(V + E) en espacio.
 */
int main() {
	FlowNetwork network = FlowNetwork();
	std::ios_base::sync_with_stdio(false);
	if (readNetwork(network)) {
		std::cout << "Maximum flow: " << fordFulkerson(network) << std::endl;
	} else {
		std::cout << "Invalid input" << std::endl;
	}
	return 0;
}
