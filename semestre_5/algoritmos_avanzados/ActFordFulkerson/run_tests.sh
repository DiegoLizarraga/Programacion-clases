#!/bin/bash
#
# Actividad - Implementación de Ford-Fulkerson (flujo máximo).
# run_tests.sh: compila main.cpp y corre cada caso de prueba de tests/inputs con entrada
# redirigida (./main < prueba), comparando la salida con la esperada de tests/expected.
# Imprime OK o FALLA en cada prueba.
# Uso (desde la carpeta del programa): bash run_tests.sh
# Autor: Diego Martin Lizarraga Sanchez - A01647334
# Fecha: 20/10/2026

passedCount=0
failedCount=0

# Cuenta e imprime el resultado de una prueba: suma uno a passedCount o a failedCount.
# @param $1 nombre de la prueba
# @param $2 estado de la comparación (0 si pasó)
# @return nada (solo actualiza los contadores e imprime el resultado)
# Complejidad: O(1) en tiempo y espacio.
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

# tr -d '\r' quita los retornos de carro que agrega Windows; en Linux no cambia nada.
for inputFile in tests/inputs/*.dimacs; do
	testName=$(basename "$inputFile" .dimacs)
	./build/main < "$inputFile" | tr -d '\r' | cmp -s - "tests/expected/$testName.out"
	recordResult "$testName" "$?"
done

echo "Correctas: $passedCount  Fallidas: $failedCount"
if [ "$failedCount" -ne 0 ]; then
	exit 1
fi
