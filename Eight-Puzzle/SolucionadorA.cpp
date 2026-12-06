#include "SolucionadorA.h"

#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

int SolucionadorA::absoluto(int x) const { // es util para la distancia Manhattan
	return x < 0 ? -x : x;
}

int SolucionadorA::distanciaManhattan(const Estado& e) const { //suma de las distancias pa
	int suma = 0;
	for (int i = 0; i < 9; i++) {
		if (e.c[i] == 0) continue;   // el hueco no cuenta
		int destino = posMeta[e.c[i]];
		suma += absoluto(i / 3 - destino / 3) + absoluto(i % 3 - destino % 3); //cuentas para sacar sumas
	}
	return suma;
}

// Número único (0 a 362879) de cada permutación, sirve de índice en la tabla de visitados
int SolucionadorA::rango(const Estado& e) const {
	int factorial[9] = { 40320, 5040, 720, 120, 24, 6, 2, 1, 1 };   // (8-i)!
	int resultado = 0;
	for (int i = 0; i < 9; i++) {
		int menores = 0;   // cuántas fichas a la derecha son menores que e.c[i]
		for (int j = i + 1; j < 9; j++)
			if (e.c[j] < e.c[i])
				menores++;
		resultado += menores * factorial[i];
	} //hace un indice que nunca se repite, cada tablero genera uno unico, ya que existen 9! diferentes posibles
	return resultado;
}

int SolucionadorA::inversiones(const Estado& e) const {
	int total = 0;
	for (int a = 0; a < 9; a++) {
		if (e.c[a] == 0)
			continue;
		for (int b = a + 1; b < 9; b++)
			if (e.c[b] != 0 && e.c[a] > e.c[b])
				total++; //hace una cuenta de cuantos numeros pegados estan invertidos en orden, ej. 6 7 estan bien, pero 7 6 estan invertidos, por lo que total se incrementa
	}
	return total; // hicimos lo mismo anteriormente para calcular si es posible llegar a un estado desde un inicio
}

bool SolucionadorA::tienenSolucion(const Estado& inicio, const Estado& meta) const { //basicamente la misma funcion divida en dos que la otra clase, pero es para esta clase
	return inversiones(inicio) % 2 == inversiones(meta) % 2;
}

bool SolucionadorA::resolver(const Estado& inicio, const Estado& metaDeseada, vector<Estado>& camino) { //funcion principal del algoritmo
	camino.clear();
	if (!tienenSolucion(inicio, metaDeseada)) return false; //no se pueden resolver

	for (int i = 0; i < 9; i++)
		posMeta[metaDeseada.c[i]] = i; //guardamos la meta deseada 

	const int SIN_VISITAR = 1000000;
	vector<Nodo> nodos;                          // todos los nodos generados (el árbol)
	vector<int> mejorG(362880, SIN_VISITAR);     // mejor g conocido de cada estado (9! posiciones)
	priority_queue<Entrada, vector<Entrada>, MayorPrioridad> abierta;   // cola de prioridad por f

	int df[4] = { -1, 1, 0, 0 };   //mismo metodo que vimos anteriormente
	int dc[4] = { 0, 0, -1, 1 };  //son para cada lado que puede haber de está

	int hInicial = distanciaManhattan(inicio); //distancia manhattan con la que se inicio
	nodos.push_back({ inicio, 0, hInicial, -1 }); //raiz del arbol
	mejorG[rango(inicio)] = 0;
	abierta.push({ hInicial, hInicial, 0 });

	while (!abierta.empty()) {
		int idx = abierta.top().idx;
		abierta.pop();
		Nodo actual = nodos[idx];   // copia, porque push_back puede mover el vector

		if (actual.g > mejorG[rango(actual.estado)]) continue; //si no es mejor salta el estado

		// comparacion si es el estado deseado
		if (actual.estado == metaDeseada) {
			for (int i = idx; i != -1; i = nodos[i].padre)
				camino.push_back(nodos[i].estado); //crea el camino en reversa desde la meta deseada
			reverse(camino.begin(), camino.end()); //la voltea para que sea un camino lineal
			return true; //sale de la funcion y confirma que se resolvio
		}

		// un hijo por cada ficha al lado del hueco
		int hueco = 0;
		for (int i = 0; i < 9; i++)
			if (actual.estado.c[i] == 0) //se gaurda la posicion donde esta el hueco
				hueco = i;
		int fila = hueco / 3, col = hueco % 3; //para guardar lugar

		for (int d = 0; d < 4; d++) {
			int nf = fila + df[d];
			int nc = col + dc[d];
			if (nf < 0 || nf > 2 || nc < 0 || nc > 2) //si sale de los bordes se ignora
				continue;

			Estado hijo = actual.estado;
			swap(hijo.c[hueco], hijo.c[nf * 3 + nc]); //intercambio del hueco con una posicion

			int g = actual.g + 1; //movimientos hasta ahora
			int r = rango(hijo);
			if (mejorG[r] <= g)
				continue;   // ya visitado con igual o mejor costo

			mejorG[r] = g;
			int h = distanciaManhattan(hijo); //calculo de la distancia del nuevo nodo
			nodos.push_back({ hijo, g, h, idx }); //se guarda en el arbol general de nodos 
			abierta.push({ g + h, h, (int)nodos.size() - 1 }); //se guarda el nodo dentro de la lista de prioridad
		}
	}
	return false;   // se agotaron los nodos sin llegar a la meta, no deberia de ocurrir pero existe por si acaso
}