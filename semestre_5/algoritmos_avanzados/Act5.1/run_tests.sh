#!/bin/bash
# Actividad 5.1 - Backtracking: el recorrido del caballo (Knight's tour)
# Compila main.cpp, corre cada prueba de tests/inputs (./main < prueba) y la compara con
# su salida en tests/expected. Dice OK o FALLA por cada una.
# Se corre asi: bash run_tests.sh
# Autores: Diego Martin Lizarraga Sanchez - A01647334
#          Victor Andre Velazquez Salcido - A01647326
# Fecha: 17/11/2026

passedCount=0
failedCount=0

# Cuenta la prueba como buena o mala y lo imprime.
# Recibe: $1 nombre de la prueba, $2 lo que regreso cmp (0 si salio igual)
# Regresa: nada
# Complejidad: O(1) en tiempo y espacio
recordResult() {
	local testName="$1"
	local checkStatus="$2"
	if [ "$checkStatus" -eq 0 ]; then
		passedCount=$((passedCount + 1))
		echo "OK     $testName"
	else
		failedCount=$((failedCount + 1))
		echo "FALLA  $testName"
	fi
}

mkdir -p build
if ! g++ -std=c++11 -O2 -Wall -Wextra -pedantic -o build/main main.cpp; then
	exit 1
fi

# el tr -d '\r' es por si se compila en Windows
for inputFile in tests/inputs/*.txt; do
	testName=$(basename "$inputFile" .txt)
	./build/main < "$inputFile" | tr -d '\r' | cmp -s - "tests/expected/$testName.out"
	recordResult "$testName" "$?"
done

echo "Correctas: $passedCount  Fallidas: $failedCount"
if [ "$failedCount" -ne 0 ]; then
	exit 1
fi
