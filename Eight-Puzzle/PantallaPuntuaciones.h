#pragma once

#include <vector>

#include "Pantalla.h"
#include "Estructuras.h"
#include "GestorPuntuaciones.h"

/* Para las puntuaciones */
class PantallaPuntuaciones : public Pantalla {
private:
	std::vector<Registro> registros;
	boton botonMenu = { 600, 800, 850, 900, "	Menu" }; //solo existe un boton para este menu

	void volverAlMenu(Pantalla*& pantalla);

public:
	PantallaPuntuaciones(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue);

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override;
	void dibujar(ALLEGRO_FONT* fuente) override;
};
