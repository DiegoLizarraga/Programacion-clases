#!/bin/bash
#
# Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
# run_experiments.sh: compila los programas, genera las instancias del experimento
# (N = 10, 50, 100, 200, 400, 600, 800 y 1000 ciudades de dsj1000.tsp con las semillas
# 1, 2 y 3), resuelve cada instancia con NN-TSP, Cheapest-link-TSP y MST-TSP usando
# entrada redirigida y escribe la tabla con el promedio y la desviación estándar.
# Uso (desde la carpeta de los programas): bash run_experiments.sh
# Autor: Diego Martin Lizarraga Sanchez - A01647334
# Fecha: 16/10/2026

# Configuración regional C (locale): awk escribe los decimales con punto en cualquier computadora.
export LC_ALL=C

readonly SIZES="10 50 100 200 400 600 800 1000"
readonly SEEDS="1 2 3"
readonly ALGORITHMS="NN CL MST"
readonly OPTIMAL_COST=18659688
readonly RESULT_FILE="results/resultados.csv"
readonly TABLE_FILE="results/tabla.md"
buildFailed=0

mkdir -p build inputs outputs results
for program in main_NN main_CL main_MST subset_generator; do
	if ! g++ -std=c++11 -O2 -Wall -Wextra -pedantic -o "build/$program" "$program.cpp"; then
		buildFailed=1
	fi
done
if [ "$buildFailed" -ne 0 ]; then
	exit 1
fi

# Cada instancia se resuelve con los tres algoritmos y su costo se guarda en el CSV.
# tr -d '\r' quita los retornos de carro que agrega Windows; en Linux no cambia nada.
echo "N,semilla,algoritmo,costo" > "$RESULT_FILE"
for size in $SIZES; do
	for seed in $SEEDS; do
		instanceFile="inputs/dsj1000_n${size}_s${seed}.tsp"
		./build/subset_generator "$size" "$seed" < dsj1000.tsp | tr -d '\r' > "$instanceFile"
		for algorithm in $ALGORITHMS; do
			outputFile="outputs/${algorithm}_n${size}_s${seed}.txt"
			"./build/main_$algorithm" < "$instanceFile" | tr -d '\r' > "$outputFile"
			tourCost=$(awk '/^Costo:/ { print $2 }' "$outputFile")
			echo "$size,$seed,$algorithm,$tourCost" >> "$RESULT_FILE"
		done
	done
	echo "Listo N = $size"
done

# Tabla con el promedio y la desviación estándar muestral (divide entre el número de
# semillas menos 1) de los costos de cada N y algoritmo, y la diferencia contra el
# óptimo para N = 1000.
awk -F "," -v OPTIMAL_COST="$OPTIMAL_COST" -v SIZE_LIST="$SIZES" -v ALGORITHM_LIST="$ALGORITHMS" '
	# Guarda el costo de cada corrida por N y algoritmo (la línea 1 es el encabezado).
	NR > 1 {
		if (!(($1, $3) in runCount)) {
			runCount[$1, $3] = 0
		}
		runCount[$1, $3]++
		cost[$1, $3, runCount[$1, $3]] = $4
	}

	# Al final imprime una fila por cada N, en el orden de SIZE_LIST, y la diferencia contra el óptimo.
	END {
		sizeCount = split(SIZE_LIST, sizeValue, " ")
		algorithmCount = split(ALGORITHM_LIST, algorithmCode, " ")
		print "| Número de ciudades | NN-TSP | Cheapest-link-TSP | MST-TSP |"
		print "|---:|---:|---:|---:|"
		for (sizeIndex = 1; sizeIndex <= sizeCount; sizeIndex++) {
			size = sizeValue[sizeIndex]
			row = "| " size " |"
			for (algorithmIndex = 1; algorithmIndex <= algorithmCount; algorithmIndex++) {
				algorithm = algorithmCode[algorithmIndex]
				count = runCount[size, algorithm]
				sum = 0
				for (run = 1; run <= count; run++) {
					sum += cost[size, algorithm, run]
				}
				average = sum / count
				squares = 0
				for (run = 1; run <= count; run++) {
					squares += (cost[size, algorithm, run] - average) ^ 2
				}
				deviation = 0
				if (count > 1) {
					deviation = sqrt(squares / (count - 1))
				}
				row = row sprintf(" %.1f ± %.1f |", average, deviation)
			}
			print row
		}

		if (("1000", "NN") in runCount) {
			print ""
			print "Diferencia contra el óptimo de las 1000 ciudades (" OPTIMAL_COST "):"
			for (algorithmIndex = 1; algorithmIndex <= algorithmCount; algorithmIndex++) {
				algorithm = algorithmCode[algorithmIndex]
				tourCost = cost["1000", algorithm, 1]
				printf "- %s: %d (%.2f%% arriba del óptimo)\n", algorithm, tourCost, (tourCost - OPTIMAL_COST) * 100 / OPTIMAL_COST
			}
		}
	}
' "$RESULT_FILE" > "$TABLE_FILE"
cat "$TABLE_FILE"
