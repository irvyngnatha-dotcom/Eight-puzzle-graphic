#include "Estado.h"

Estado aEstado(Ficha t[3][3]) { //conversion de matriz a lista
	Estado e;
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			e.c[i * 3 + j] = t[i][j].valor;
	return e;
}