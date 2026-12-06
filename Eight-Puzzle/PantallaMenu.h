#pragma once

#include "Pantalla.h"
#include "Estructuras.h"

//pantalla inicial de todo el programa, solo tiene botones para llamar a otras clases
class PantallaMenu : public Pantalla {
private:
	boton botones[4] = {
		{ 600, 250, 850, 350, "Jugar nivel 1" },
		{ 600, 400, 850, 500, "Jugar nivel 2" },
		{ 600, 550, 850, 650, "Jugar automático" },
		{ 600, 700, 850, 800, "Puntuaciones" }
	};
	ALLEGRO_FONT* fuenteTitulo;

public:
	PantallaMenu(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue);
	~PantallaMenu();

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override; //eventos para los botones del menu
	void dibujarTitulo(); //dibujo con sombras ufff
	void dibujar(ALLEGRO_FONT* fuente) override; //dibujo del menu de inicio
};