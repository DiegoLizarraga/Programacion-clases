#!/bin/bash
#
# Actividad 3.3 - Comparación de heurísticas para el problema del agente viajero (TSP).
# run_tests.sh: compila los programas y corre los casos de prueba con entrada redirigida
# (./programa < prueba). Compara la salida de main_NN, main_CL, main_MST y main con la
# salida esperada de tests/expected, y revisa que subset_generator genere bien una
# instancia y rechace argumentos inválidos. Imprime OK o FALLA en cada prueba.
# Uso (desde la carpeta de los programas): bash run_tests.sh
# Autor: Diego Martin Lizarraga Sanchez - A01647334
# Fecha: 16/10/2026

readonly SOLVERS="main_NN main_CL main_MST main"
passedCount=0
failedCount=0
buildFailed=0

# Cuenta e imprime el resultado de una prueba: suma uno a passedCount o a failedCount.
# @param $1 nombre de la prueba
# @param $2 programa que se probó
# @param $3 estado de la revisión (0 si pasó)
# @return nada (solo actualiza los contadores e imprime el resultado)
# Complejidad: O(1) en tiempo y espacio.
recordResult() {
	local testName="$1"
	local programName="$2"
	local checkStatus="$3"
	if [ "$checkStatus" -eq 0 ]; then
		passedCount=$((passedCount + 1))
		echo "OK     $testName ($programName)"
	else
		failedCount=$((failedCount + 1))
		echo "FALLA  $testName ($programName)"
	fi
}

mkdir -p build
for program in $SOLVERS subset_generator; do
	if ! g++ -std=c++11 -O2 -Wall -Wextra -pedantic -o "build/$program" "$program.cpp"; then
		buildFailed=1
	fi
done
if [ "$buildFailed" -ne 0 ]; then
	exit 1
fi

# Pruebas de los programas que resuelven el TSP. tr -d '\r' quita los retornos de carro
# que agrega Windows; en Linux no cambia nada.
for inputFile in tests/inputs/*.tsp; do
	testName=$(basename "$inputFile" .tsp)
	for program in $SOLVERS; do
		"./build/$program" < "$inputFile" | tr -d '\r' | cmp -s - "tests/expected/${testName}_$program.out"
		recordResult "$testName" "$program" "$?"
	done
done

# Pruebas del generador: N = 10 con la semilla 1 debe dar la instancia de la prueba 10,
# y N = 0, N = 1001 y una semilla negativa deben rechazarse (estado de salida 1).
./build/subset_generator 10 1 < dsj1000.tsp | tr -d '\r' | cmp -s - tests/inputs/test10_dsj1000_n10_s1.tsp
recordResult "generador_n10_semilla1" "subset_generator" "$?"
for arguments in "0 1" "1001 1" "10 -1"; do
	./build/subset_generator $arguments < dsj1000.tsp > /dev/null 2>&1
	[ "$?" -eq 1 ]
	rejectStatus=$?
	testName=$(echo "generador_rechaza_$arguments" | tr ' ' '_')
	recordResult "$testName" "subset_generator" "$rejectStatus"
done

echo "Correctas: $passedCount  Fallidas: $failedCount"
if [ "$failedCount" -ne 0 ]; then
	exit 1
fi
