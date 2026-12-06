#include "PantallaMenu.h"
#include "PantallaObjetivo.h"
#include "PantallaJuegoAutomatico.h"
#include "PantallaPuntuaciones.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

using namespace std;

PantallaMenu::PantallaMenu(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue), fuenteTitulo(al_load_font("balatro.ttf", 90, 0)) {}

PantallaMenu::~PantallaMenu() {
	if (fuenteTitulo) al_destroy_font(fuenteTitulo); // libera la fuente del título
}

void PantallaMenu::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) { //eventos para los botones del menu
	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) return;

	for (auto b : botones) {
		if (b.contiene(ev.mouse.x, ev.mouse.y)) {
			if (b.texto == "Jugar nivel 1") {
				Pantalla* aux = pantalla;
				pantalla = new PantallaObjetivo(display, event_queue);
				delete aux;

				return;
			}
			else if (b.texto == "Jugar nivel 2") {
				Pantalla* aux = pantalla;
				pantalla = new PantallaObjetivo(display, event_queue, true);
				delete aux;

				return;
			}
			else if (b.texto == "Jugar automático") {
				Pantalla* aux = pantalla;
				pantalla = new PantallaJuegoAutomatico(display, event_queue);
				delete aux;

				return;
			}
			else if (b.texto == "Puntuaciones") {
				Pantalla* aux = pantalla;
				pantalla = new PantallaPuntuaciones(display, event_queue);
				delete aux;

				return;
			}
		}
	}
}

void PantallaMenu::dibujarTitulo() { //dibujo con sombras ufff
	al_draw_text(fuenteTitulo, al_map_rgb(40, 20, 0), 730, 75, ALLEGRO_ALIGN_CENTER, "8-PUZZLE");   // sombra
	al_draw_text(fuenteTitulo, al_map_rgb(102, 51, 0), 725, 70, ALLEGRO_ALIGN_CENTER, "8-PUZZLE");  // texto principal
}

void PantallaMenu::dibujar(ALLEGRO_FONT* fuente) { //dibujo del menu de inicio
	dibujarTitulo();
	for (auto b : botones) {
		al_draw_filled_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 102, 204));
		al_draw_text(fuente, al_map_rgb(255, 255, 255), (b.x1 + b.x2) / 2, (b.y1 + b.y2) / 2 - al_get_font_line_height(fuente) / 2,
			ALLEGRO_ALIGN_CENTER, b.texto.c_str());
		al_draw_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 0, 0), 4);
	}
}