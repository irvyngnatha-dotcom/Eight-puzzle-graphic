#include "PantallaObjetivo.h"
#include "PantallaMenu.h"
#include "PantallaJuegoManual.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include <algorithm>

using namespace std;

PantallaObjetivo::PantallaObjetivo(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo) : Pantalla(display, event_queue), porTiempo(porTiempo) {
	for (int i = 0; i < 3; i++) { //esta pantalla se usa para llamar al juego manual, se agreg[o ya que se pidio que se pueda elegir el objetivo
		for (int j = 0; j < 3; j++) {
			meta[i][j].x1 = origenX + j * lado;
			meta[i][j].y1 = origenY + i * lado;
			meta[i][j].x2 = origenX + (j + 1) * lado;
			meta[i][j].y2 = origenY + (i + 1) * lado;
		} //se crean los cuadrados
	}
	restablecer();
}

void PantallaObjetivo::restablecer() { //igual al anterior
	for (int i = 0; i < 9; i++)
		meta[i / 3][i % 3].valor = (i + 1) % 9;
	selFila = -1;
	selCol = -1;
}

void PantallaObjetivo::volverAlMenu(Pantalla*& pantalla) {
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}

void PantallaObjetivo::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) {
	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
		return;

	for (auto b : botones) { //comportamiento de los botones
		if (!b.contiene(ev.mouse.x, ev.mouse.y))
			continue;

		if (b.texto == "Jugar") {
			int objetivo[9];
			for (int i = 0; i < 9; i++)
				objetivo[i] = meta[i / 3][i % 3].valor;
			Pantalla* aux = pantalla;
			pantalla = new PantallaJuegoManual(display, event_queue, porTiempo, objetivo);
			delete aux;
		}
		else if (b.texto == "Restablecer") {
			restablecer();
		}
		else if (b.texto == "Menu") {
			volverAlMenu(pantalla);
		}
		return;
	}

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (!meta[i][j].contiene(ev.mouse.x, ev.mouse.y))
				continue;

			if (selFila == -1) { //para seleccionar en la edicion para elegir la meta
				selFila = i;
				selCol = j;
			}
			else {
				swap(meta[selFila][selCol].valor, meta[i][j].valor); // si es la misma ficha no cambia nada
				selFila = -1; //cambios y se quitan
				selCol = -1;
			}
			return;
		}
	}
}

void PantallaObjetivo::dibujar(ALLEGRO_FONT* fuente) { //dibujo de los recuadros y botones
	float altoFuente = al_get_font_line_height(fuente);

	al_draw_text(fuente, al_map_rgb(0, 0, 0), origenX + 1.5f * lado, origenY - altoFuente - 20, ALLEGRO_ALIGN_CENTER, "Elige el objetivo");
	al_draw_text(fuente, al_map_rgb(60, 60, 60), origenX + 1.5f * lado, origenY + 3 * lado + 30, ALLEGRO_ALIGN_CENTER, "Haz clic en dos fichas para intercambiarlas");

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			const Ficha& f = meta[i][j];
			if (f.valor != 0) {
				al_draw_filled_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(102, 51, 0));
				al_draw_textf(fuente, al_map_rgb(255, 240, 200), (f.x1 + f.x2) / 2, (f.y1 + f.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%d", f.valor);
			}
			else {
				al_draw_filled_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(40, 20, 0));
			}

			if (selFila == i && selCol == j)
				al_draw_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(255, 200, 0), 8);
			else
				al_draw_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(0, 0, 0), 4);
		}
	}

	for (auto b : botones) {
		al_draw_filled_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 102, 204));
		al_draw_text(fuente, al_map_rgb(255, 255, 255), (b.x1 + b.x2) / 2, (b.y1 + b.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, b.texto.c_str());
		al_draw_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 0, 0), 4);
	}
}