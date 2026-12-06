#pragma once

#include <string>

#include "Pantalla.h"
#include "Estructuras.h"

class PantallaAlias : public Pantalla { // pantalla para guardar la puntuacion obtenida antes
private:
	std::string alias;
	int puntos;
	boton botones[1] = { //es un vector por si se ocurria algo extra para meter
		{ 625, 520, 825, 600, "Guardar" }
	};

	void guardarYMostrar(Pantalla*& pantalla); // Guarda los puntos en el archivo y muestra las puntuaciones

public:
	PantallaAlias(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, int puntos);

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override;
	void dibujar(ALLEGRO_FONT* fuente) override; //dibujo principal
};