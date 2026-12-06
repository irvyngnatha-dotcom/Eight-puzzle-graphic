#pragma once

#include "Estructuras.h"

struct Estado { //estado del tablero actual
	int c[9]; //es como una lista en lugar de una matriz

	bool operator==(const Estado& otro) const { //sobrecargado para revisar si son iguales o no
		for (int i = 0; i < 9; i++)
			if (c[i] != otro.c[i]) return false;
		return true;
	}
};

Estado aEstado(Ficha t[3][3]); //conversion de matriz a lista#pragma once
