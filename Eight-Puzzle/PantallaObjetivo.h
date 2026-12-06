#pragma once

#include "Pantalla.h"
#include "Estructuras.h"

class PantallaObjetivo : public Pantalla {
private:
	Ficha meta[3][3];
	bool porTiempo;
	float lado = 150;
	float origenX = 700;
	float origenY = 350;
	int selFila = -1;
	int selCol = -1;
	boton botones[3] = {
		{ 1300, 500, 1600, 600, "Jugar" },
		{ 1300, 650, 1600, 750, "Restablecer" },
		{ 1300, 800, 1600, 900, "Menu" }
	};

	void restablecer(); //igual al anterior
	void volverAlMenu(Pantalla*& pantalla);

public:
	PantallaObjetivo(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo = false);

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override;
	void dibujar(ALLEGRO_FONT* fuente) override; //dibujo de los recuadros y botones
};