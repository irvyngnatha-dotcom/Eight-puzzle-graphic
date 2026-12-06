#pragma once

#include <vector>
#include "Estado.h"

class SolucionadorA { // algoritmo que fue encargado
private:
	struct Nodo {
		Estado estado;
		int g;           // movimientos realizados desde el inicio
		int h;           // distancia Manhattan a la meta
		int padre;       // índice del nodo padre 
	};

	struct Entrada {
		int f;     // f(n) = g(n) + h(n)
		int h;
		int idx;
	};

	struct MayorPrioridad { // para priority queue
		bool operator()(const Entrada& a, const Entrada& b) const { //sobrecarga para determinar cual es una mejor obcion dentro de la cola de prioridad
			if (a.f != b.f) return a.f > b.f;
			return a.h > b.h;
		}
	};

	int posMeta[9] = {};

	int absoluto(int x) const; // es util para la distancia Manhattan
	int distanciaManhattan(const Estado& e) const; //suma de las distancias pa
	int rango(const Estado& e) const; // Número único (0 a 362879) de cada permutación, sirve de índice en la tabla de visitados
	int inversiones(const Estado& e) const;

public:
	bool tienenSolucion(const Estado& inicio, const Estado& meta) const; //basicamente la misma funcion divida en dos que la otra clase, pero es para esta clase
	bool resolver(const Estado& inicio, const Estado& metaDeseada, std::vector<Estado>& camino); //funcion principal del algoritmo
};