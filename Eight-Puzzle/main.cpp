/*  PROYECTO DE EIGHT PUZZLE  */

#include <allegro5/allegro.h>
#include <allegro5/utf8.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>

#include <iostream>
#include <string>
#include <time.h>

#include "Pantalla.h"
#include "PantallaMenu.h"

using namespace std;

int main() { //cosas de allegro
	al_init();
	al_install_mouse();
	al_install_keyboard();
	al_init_font_addon();
	al_init_ttf_addon();
	al_init_primitives_addon();
	al_init_native_dialog_addon();

	srand(time(NULL));

	ALLEGRO_MONITOR_INFO pantalla; //cosas del display, pantalla
	al_get_monitor_info(0, &pantalla);
	int anchoP = pantalla.x2 - pantalla.x1;
	int altoP = pantalla.y2 - pantalla.y1;

	ALLEGRO_FONT* fuente = al_load_ttf_font("fuente1.ttf", 24, 0); // -75, para que no cubra todo todo
	Pantalla* pantallaActual = new PantallaMenu(al_create_display(anchoP, altoP - 75), al_create_event_queue());

	bool salir = false;

	/* Registro de eventos de allegro */
	ALLEGRO_EVENT ev;
	al_register_event_source(pantallaActual->getEventQueue(), al_get_display_event_source(pantallaActual->getDisplay()));
	al_register_event_source(pantallaActual->getEventQueue(), al_get_mouse_event_source());
	al_register_event_source(pantallaActual->getEventQueue(), al_get_keyboard_event_source());
	ALLEGRO_TIMER* temporizador = al_create_timer(0.1);
	al_register_event_source(pantallaActual->getEventQueue(), al_get_timer_event_source(temporizador));
	al_start_timer(temporizador);

	while (!salir) { //bucle que hace solo hace llamadas a lo principal, polimorfismo
		al_clear_to_color(al_map_rgb(224, 224, 224));
		pantallaActual->dibujar(fuente);
		al_flip_display();

		al_wait_for_event(pantallaActual->getEventQueue(), &ev);
		if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			salir = true;
		}
		else {
			pantallaActual->evento(ev, pantallaActual);
		}
	}
	/* Destrucciones y libreacion de memoria */
	ALLEGRO_DISPLAY* d = pantallaActual->getDisplay();
	ALLEGRO_EVENT_QUEUE* q = pantallaActual->getEventQueue();
	delete pantallaActual;
	al_destroy_timer(temporizador);
	al_destroy_font(fuente);
	al_destroy_event_queue(q);
	al_destroy_display(d);

	return 0;
}