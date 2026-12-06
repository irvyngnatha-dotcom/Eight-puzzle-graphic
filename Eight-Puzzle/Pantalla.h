#pragma once

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

class Pantalla { // contiene el display y cola de eventos compartidas entre pantallas
protected:
	ALLEGRO_DISPLAY* display;
	ALLEGRO_EVENT_QUEUE* event_queue;

public:
	Pantalla(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue);
	ALLEGRO_DISPLAY* getDisplay();
	ALLEGRO_EVENT_QUEUE* getEventQueue();
	virtual ~Pantalla() = default;
	virtual void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) = 0;
	virtual void dibujar(ALLEGRO_FONT* fuente) = 0;
};