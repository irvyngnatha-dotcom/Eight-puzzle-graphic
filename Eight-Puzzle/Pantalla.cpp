#include "Pantalla.h"

Pantalla::Pantalla(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : display(display), event_queue(event_queue) {}

ALLEGRO_DISPLAY* Pantalla::getDisplay() { return display; }

ALLEGRO_EVENT_QUEUE* Pantalla::getEventQueue() { return event_queue; }