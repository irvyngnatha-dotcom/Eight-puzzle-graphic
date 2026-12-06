
#pragma once

#include <string>

struct boton { //estructura de boton con elementos necesarios
	float x1, y1, x2, y2;
	std::string texto;

	bool contiene(float x, float y) const {
		return x >= x1 && x <= x2 && y >= y1 && y <= y2;
	}
};

struct Ficha { //casi igual a boton pero con int
	int valor;
	float x1, y1, x2, y2;

	bool contiene(float x, float y) const {
		return x >= x1 && x <= x2 && y >= y1 && y <= y2;
	}
};