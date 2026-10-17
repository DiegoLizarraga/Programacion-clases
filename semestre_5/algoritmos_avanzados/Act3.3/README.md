# Actividad 3.3 - Heurísticas para el problema del agente viajero (TSP)

**Autor:** Diego Martin Lizarraga Sanchez - A01647334

**Fecha:** 16/10/2026

El TSP busca el circuito de Hamilton de peso mínimo en un grafo completo. Aquí se comparan tres heurísticas con subconjuntos aleatorios de `dsj1000.tsp`:

| Código | Programa | Heurística | Base en las presentaciones |
|---|---|---|---|
| NN | `main_NN.cpp` | Vecino más cercano (NN-TSP) | presentación 18 |
| CL | `main_CL.cpp` | Cheapest-link (Cheapest-link-TSP) | presentación 18, con los conjuntos disjuntos de Kruskal (presentación 19) |
| MST | `main_MST.cpp` | Árbol de expansión mínima (MST-TSP) | Prim de la presentación 19 (que menciona que el recorrido óptimo del TSP pesa menos que el doble del MST) y un recorrido DFS |

## 1. Archivos

| Archivo o carpeta | Contenido |
|---|---|
| `main_NN.cpp`, `main_CL.cpp`, `main_MST.cpp` | Un programa por heurística. Cada uno lee una instancia de la entrada estándar e imprime el recorrido y su costo. |
| `main.cpp` | Corre las tres heurísticas sobre la misma entrada para compararlas (tiene las mismas funciones que los otros tres). |
| `subset_generator.cpp` | Escoge `N` ciudades al azar de `dsj1000.tsp` con una semilla (para armar el experimento). |
| `run_experiments.sh` | Compila, genera las 24 instancias del experimento, las resuelve y escribe la tabla. |
| `run_tests.sh` | Compila y corre todos los casos de prueba, comparando con la salida esperada. |
| `dsj1000.tsp` | Instancia original: 1000 ciudades con distancia `CEIL_2D`. La actividad da como costo óptimo 18659688. |
| `inputs/` | Las 24 instancias del experimento: `dsj1000_n<N>_s<semilla>.tsp`. |
| `outputs/` | La salida de cada corrida: `<NN, CL o MST>_n<N>_s<semilla>.txt`. |
| `results/` | `resultados.csv` (una línea por corrida) y `tabla.md` (la tabla de la sección 6). |
| `tests/` | Entradas de prueba (`tests/inputs/`) y salidas esperadas (`tests/expected/`). |

## 2. Cómo compilar y correr

```bash
g++ -std=c++11 -O2 -o main_NN main_NN.cpp
./main_NN < dsj1000.tsp
```

Lo mismo funciona con `main_CL.cpp`, `main_MST.cpp` y `main.cpp`. Cada `.cpp` es un programa completo y se compila por separado. También funciona `g++ main_CL.cpp` y luego `./a.out < in.txt` (con g++ 6 o más nuevo; con uno más viejo hay que agregar `-std=c++11`). Los programas compilan sin errores ni warnings: se probaron en Windows con g++ 16.2 (MinGW-w64) y `-Wall -Wextra -pedantic` en C++11, C++14, C++17 y C++20.

Para repetir el experimento y las pruebas:

```bash
bash run_experiments.sh    # genera build/, inputs/, outputs/ y results/
bash run_tests.sh          # OK o FALLA en cada caso de prueba
```

## 3. Entrada y salida

**Entrada** (entrada estándar): un archivo en formato TSPLIB como `dsj1000.tsp`. Primero viene el encabezado (`NAME`, `DIMENSION`, `EDGE_WEIGHT_TYPE`, ...), después `NODE_COORD_SECTION` con una línea `id x y` por ciudad y al final `EOF`.

- Los programas no usan `DIMENSION` ni `EDGE_WEIGHT_TYPE`: leen todas las ciudades que vienen después de `NODE_COORD_SECTION`, y el `EOF` es opcional.
- Siempre usan la distancia `CEIL_2D`, la de `dsj1000`: la distancia euclidiana redondeada hacia arriba.
- Si no aparece `NODE_COORD_SECTION`, no se lee ninguna ciudad.

**Salida** (ejemplo: `./main_CL < tests/inputs/test05_cuadrado_cruzado.tsp`):

```
Algoritmo: Cheapest-link-TSP
Ciudades: 4
Recorrido: 1 3 2 4 1
Costo: 40
```

El recorrido usa los números de ciudad del archivo y termina otra vez en la ciudad inicial.

- `main_MST` además imprime `Peso del MST: <w>`, el peso del árbol de expansión mínima.
- `main` imprime los tres resultados en este orden, separados por una línea en blanco: NN-TSP, Cheapest-link-TSP y MST-TSP (con `Peso del MST`).
- Si no hay ciudades, los programas imprimen `No se encontraron ciudades en la entrada.` (`main` lo imprime una sola vez).

## 4. Algoritmos

La presentación 18 dice que en NN y en cheapest-link los empates se rompen al azar. Aquí se rompen siempre de la misma forma, para que la misma entrada dé el mismo recorrido y las pruebas se puedan repetir:

- NN y EXTRACT-MIN escogen la ciudad que aparece primero en el archivo.
- Cheapest-link ordena las aristas del mismo costo como pares (i, j) de posiciones en el archivo, con i < j: primero por i y luego por j, de menor a mayor.
- En Prim, DECREASE-KEY solo cambia el padre `π` si la nueva arista es estrictamente más ligera (`<`, como en el pseudocódigo), así que en un empate el padre sigue siendo la ciudad que entró antes al árbol.

**NN-TSP** (`main_NN.cpp`). Empieza en la primera ciudad del archivo y siempre avanza a la ciudad no visitada más cercana. Al final regresa al inicio. Son `n - 1` búsquedas de O(n), así que tarda **O(n²)** y usa **O(n)** de memoria.

**Cheapest-link-TSP** (`main_CL.cpp`). Funciona igual que Kruskal, con una regla más:

1. Arma las `n(n - 1)/2` aristas y las ordena de la más barata a la más cara.
2. Acepta una arista solo si sus dos ciudades tienen menos de dos aristas y si no cierra un ciclo antes de tiempo.
   - El ciclo se revisa con conjuntos disjuntos: MAKE-SET, FIND-SET y UNION.
   - Cada conjunto es un camino del recorrido que se va armando.
3. Con `n - 1` aristas queda un camino que pasa por todas las ciudades, y se cierra uniendo sus dos extremos. El recorrido se escribe desde la primera ciudad del archivo, empezando por el vecino que se le unió primero.

Ordenar las aristas es lo que más tarda: **O(n² log n)** de tiempo. Guardar todas las aristas usa **O(n²)** de memoria.

**MST-TSP** (`main_MST.cpp`).

1. Construye el árbol de expansión mínima con Prim desde la primera ciudad, con `key`, el padre `π`, EXTRACT-MIN y DECREASE-KEY.
   - La cola de prioridad es un arreglo, así que Prim tarda O(n²).
   - Con el montículo de la presentación, Prim tardaría O(E lg V) = O(n² log n), porque en el grafo completo V = n y E = n(n - 1)/2.
2. Visita las ciudades del árbol en preorden (DFS) desde la raíz. Los hijos de cada ciudad se visitan en el orden en que entraron al árbol. Equivale a caminar alrededor del árbol y saltarse las ciudades repetidas.

En total tarda **O(n²)** y usa **O(n)** de memoria.

El recorrido cuesta a lo más el doble del óptimo, por tres razones:

- Caminar alrededor del árbol pasa dos veces por cada arista, así que cuesta el doble del peso del árbol.
- `CEIL_2D` con coordenadas enteras cumple la desigualdad del triángulo, así que saltarse las ciudades repetidas no aumenta el costo.
- El árbol nunca pesa más que el recorrido óptimo: si al recorrido óptimo se le quita una arista, queda un árbol de expansión.

Juntando las tres razones: costo del recorrido ≤ 2 × peso del árbol ≤ 2 × costo óptimo.

## 5. Complejidad de cada función

`n` es el número de ciudades, `L` el tamaño de la entrada y `m` el número de ciudades escogidas por el generador. La misma complejidad está en el comentario de cada función.

**Funciones comunes** (iguales en `main_NN.cpp`, `main_CL.cpp`, `main_MST.cpp` y `main.cpp`)

| Función | Qué hace | Tiempo | Espacio |
|---|---|---|---|
| `readCities` | lee las ciudades (se salta el encabezado) | O(L) | O(n) |
| `computeDistance` | distancia `CEIL_2D` entre dos ciudades | O(1) | O(1) |
| `computeTourCost` | costo del recorrido cerrado | O(n) | O(1) |
| `printTour` | imprime el recorrido y su costo | O(n) | O(1) |

**`main_NN.cpp`**

| Función | Qué hace | Tiempo | Espacio |
|---|---|---|---|
| `findNearestCity` | ciudad no visitada más cercana | O(n) | O(1) |
| `nearestNeighborTour` | heurística del vecino más cercano | O(n²) | O(n) |
| `main` | lee, resuelve e imprime | O(L + n²) | O(n) |

**`main_CL.cpp`**

| Función | Qué hace | Tiempo | Espacio |
|---|---|---|---|
| `isCheaperEdge` | orden de las aristas (costo y luego ciudades) | O(1) | O(1) |
| `buildSortedEdges` | todas las aristas ordenadas por costo | O(n² log n) | O(n²) |
| `makeSets` | MAKE-SET de todas las ciudades | O(n) | O(n) |
| `findSet` | FIND-SET | O(1) | O(1) |
| `unionSets` | UNION de dos conjuntos | O(n) | O(1) |
| `selectCheapestLinks` | escoge las aristas de cheapest-link | O(n² log n) | O(n²) |
| `closeCircuit` | une los dos extremos del camino | O(n) | O(1) |
| `walkCircuit` | convierte el circuito en un recorrido | O(n) | O(n) |
| `cheapestLinkTour` | heurística cheapest-link | O(n² log n) | O(n²) |
| `main` | lee, resuelve e imprime | O(L + n² log n) | O(n²) |

**`main_MST.cpp`**

| Función | Qué hace | Tiempo | Espacio |
|---|---|---|---|
| `extractMin` | EXTRACT-MIN sobre el arreglo de `key` | O(n) | O(1) |
| `primMinimumSpanningTree` | algoritmo de Prim | O(n²) | O(n) |
| `preorderWalk` | recorrido en preorden (DFS) | O(n) | O(n) |
| `spanningTreeTour` | arma el recorrido con el árbol ya construido (hijos en el orden en que entraron al árbol, y preorden) | O(n) | O(n) |
| `main` | lee, resuelve e imprime | O(L + n²) | O(n) |

**`main.cpp`**: tiene las mismas funciones. Su `main` corre las tres heurísticas: O(L + n² log n) de tiempo y O(n²) de espacio.

**`subset_generator.cpp`**

| Función | Qué hace | Tiempo | Espacio |
|---|---|---|---|
| `readCityLines` | lee las líneas de las ciudades | O(L) | O(L) |
| `chooseRandomCities` | escoge `m` ciudades al azar y las ordena | O(n + m log m) | O(n) |
| `writeInstance` | escribe la nueva instancia | O(m) | O(1) |
| `main` | lee los argumentos, escoge y escribe | O(L + m log m) | O(L) |

**`run_tests.sh`**: su única función, `recordResult`, cuenta e imprime el resultado de una prueba: O(1) de tiempo y espacio.

## 6. Experimento y resultados

**Cómo se hizo:**

- Se hizo el caso ideal que describe la actividad: tres corridas por renglón (semillas 1, 2 y 3), y se reportan el promedio y la desviación estándar.
- Para cada número de ciudades `N` y cada semilla, `subset_generator` escoge `N` de las 1000 ciudades al azar con `std::mt19937(semilla)`, que da los mismos números en cualquier compilador (`rand()` no).
  - Las ciudades conservan su número y su orden del archivo original.
  - Las tres heurísticas resuelven exactamente la misma instancia (`inputs/`).
- La desviación estándar es la muestral: se divide entre 2, el número de semillas menos 1.
- Para `N = 1000` solo hay un subconjunto posible (la instancia completa), así que las tres semillas dan lo mismo y la desviación es 0.

**Costo del recorrido: promedio ± desviación estándar (semillas 1, 2 y 3)**

| Número de ciudades | NN-TSP | Cheapest-link-TSP | MST-TSP |
|---:|---:|---:|---:|
| 10 | 3360141.7 ± 412241.0 | 3189843.7 ± 519294.4 | 3400680.3 ± 532216.8 |
| 50 | 6025417.3 ± 494407.6 | 5572718.3 ± 524167.4 | 6598267.0 ± 378165.7 |
| 100 | 8097056.7 ± 473847.8 | 7353365.7 ± 387944.0 | 8762909.0 ± 529588.2 |
| 200 | 11475102.0 ± 455671.7 | 10660296.7 ± 97668.3 | 11534402.0 ± 150474.5 |
| 400 | 15631326.3 ± 470300.8 | 14830844.3 ± 418947.7 | 15702443.0 ± 291007.9 |
| 600 | 18222690.0 ± 1152589.8 | 17706703.0 ± 651933.2 | 19300791.7 ± 563206.9 |
| 800 | 21786921.7 ± 525000.9 | 19869543.3 ± 646560.7 | 22051176.3 ± 303067.0 |
| 1000 | 24631468.0 ± 0.0 | 21706226.0 ± 0.0 | 25087264.0 ± 0.0 |

**Diferencia contra el óptimo de las 1000 ciudades (18659688)**

| Algoritmo | Costo | Arriba del óptimo |
|---|---:|---:|
| NN-TSP | 24631468 | 32.00% |
| Cheapest-link-TSP | 21706226 | 16.33% |
| MST-TSP | 25087264 | 34.45% |

Nota: TSPLIB da 18659688 como óptimo de `dsj1000` con la distancia `EUC_2D` (redondeo al entero más cercano). Con `CEIL_2D`, la que usan los programas, el óptimo es 18660188. Con ese valor las diferencias son 32.00%, 16.32% y 34.44%, casi iguales.

**Análisis:**

- En promedio, cheapest-link da los recorridos más cortos en todos los tamaños; el vecino más cercano queda en segundo lugar y MST-TSP en tercero. Con las 1000 ciudades, cheapest-link queda 16.33% arriba del óptimo, contra 32.00% de NN y 34.45% de MST-TSP.
- Cheapest-link no gana en todas las instancias:
  - Con `N = 600` y semilla 2, el vecino más cercano encuentra un recorrido más corto (17114056 contra 17883111).
  - Con `N = 10` y semilla 1, NN y MST-TSP encuentran el mismo recorrido, más corto que el de cheapest-link (2939491 contra 3054450).
  - Con `N = 10` y semilla 3, NN empata con cheapest-link (3763424).
- El vecino más cercano toma decisiones baratas al principio, pero al final tiene que dar saltos largos para llegar a las ciudades que dejó atrás.
- MST-TSP queda en tercer lugar en promedio, aunque le gana a NN en 5 de las 24 instancias. Su ventaja es la garantía para el peor caso: es la única de las tres con un factor de aproximación constante, porque su recorrido cuesta a lo más el doble del óptimo. La presentación 18 le da al vecino más cercano un factor de log |V|, que crece con el número de ciudades. Con las 1000 ciudades, el árbol pesa 15905767 y el recorrido cuesta 25087264 ≤ 2 × 15905767 = 31811534.
- Las desviaciones estándar vienen de que cada semilla escoge ciudades distintas, y `dsj1000` tiene las ciudades agrupadas. No vienen de los algoritmos, que con la misma entrada siempre dan el mismo recorrido. Son grandes con pocas ciudades (de 12% a 16% del promedio con `N = 10`), y desde `N = 100` quedan abajo de 7%.
- Las tres son rápidas: con `N = 1000`, cada programa termina en menos de un segundo, contando la lectura del archivo. Cheapest-link es el más lento porque guarda y ordena todas las aristas (499500 con 1000 ciudades).

## 7. Casos de prueba

Las entradas están en `tests/inputs/` y la salida esperada de cada programa en `tests/expected/<prueba>_<programa>.out`. `bash run_tests.sh` corre cada prueba con entrada redirigida en `main_NN`, `main_CL`, `main_MST` y `main`, y además revisa el generador: 48 pruebas en total. Costos esperados:

| # | Archivo | Qué revisa | NN | CL | MST |
|---|---|---|---:|---:|---:|
| 1 | `test01_sin_ciudades.tsp` | caso extremo: encabezado sin ciudades | mensaje | mensaje | mensaje |
| 2 | `test02_una_ciudad.tsp` | caso extremo: una ciudad (recorrido `1 1`) | 0 | 0 | 0 |
| 3 | `test03_dos_ciudades.tsp` | caso extremo: dos ciudades, ida y vuelta (5 + 5) | 10 | 10 | 10 |
| 4 | `test04_coordenadas_negativas.tsp` | coordenadas negativas y redondeo `CEIL_2D` (2 + 3 + 3) | 8 | 8 | 8 |
| 5 | `test05_cuadrado_cruzado.tsp` | cuadrado en orden cruzado (el orden del archivo cuesta 50) | 40 | 40 | 40 |
| 6 | `test06_colineales.tsp` | cinco ciudades sobre una recta, en desorden: de un extremo al otro y de regreso (10 + 10) | 20 | 20 | 20 |
| 7 | `test07_repetidas.tsp` | tres ciudades en el mismo punto (distancia 0) y una cuarta a distancia 3: ida y vuelta (3 + 3) | 6 | 6 | 6 |
| 8 | `test08_coordenadas_grandes.tsp` | coordenadas de 10⁹: el costo (4 × 10⁹) no cabe en un `int` de 32 bits, cuyo máximo es 2147483647 | 4000000000 | 4000000000 | 4000000000 |
| 9 | `test09_windows_sin_eof.tsp` | archivo con fin de línea de Windows y sin `EOF`: rombo de lado 5 (4 × 5) | 20 | 20 | 20 |
| 10 | `test10_dsj1000_n10_s1.tsp` | 10 ciudades al azar de dsj1000 (semilla 1) | 2939491 | 3054450 | 2939491 |
| 11 | `test11_dsj1000.tsp` | la instancia completa (1000 ciudades) | 24631468 | 21706226 | 25087264 |

Los recorridos y costos esperados de las pruebas 2 a 9 se calcularon a mano. Por ejemplo, en la 5 las tres heurísticas encuentran el perímetro 40 y no usan las diagonales de costo 15. Las pruebas 10 y 11 se revisaron con una implementación independiente.

Pruebas del generador (`subset_generator`):

| Prueba | Qué revisa |
|---|---|
| `generador_n10_semilla1` | `./subset_generator 10 1 < dsj1000.tsp` produce exactamente la entrada de la prueba 10 |
| `generador_rechaza_0_1` | `N = 0` se rechaza (estado de salida 1) |
| `generador_rechaza_1001_1` | `N` mayor que el número de ciudades se rechaza |
| `generador_rechaza_10_-1` | una semilla negativa se rechaza |
