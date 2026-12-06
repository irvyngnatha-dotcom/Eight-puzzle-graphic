#include "PantallaAlias.h"
#include "PantallaPuntuaciones.h"
#include "GestorPuntuaciones.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

using namespace std;

PantallaAlias::PantallaAlias(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, int puntos) : Pantalla(display, event_queue), puntos(puntos) {}

// Guarda los puntos en el archivo y muestra las puntuaciones
void PantallaAlias::guardarYMostrar(Pantalla*& pantalla) {
	if (alias.size() != 3) return;

	GestorPuntuaciones gestor;
	gestor.registrarPuntos(alias, puntos); //guarda el registro

	Pantalla* nueva = new PantallaPuntuaciones(display, event_queue); //se crea la nueva pantalla para dejarle el mando
	Pantalla* aux = pantalla;
	pantalla = nueva;
	delete aux; //se libera lo actual
}

void PantallaAlias::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) {
	if (ev.type == ALLEGRO_EVENT_KEY_CHAR) {
		int tecla = ev.keyboard.keycode;
		if (tecla == ALLEGRO_KEY_ENTER || tecla == ALLEGRO_KEY_PAD_ENTER) { //para poderlo guardar dando enter
			guardarYMostrar(pantalla);
			return;
		}
		if (tecla == ALLEGRO_KEY_BACKSPACE) { //quitar caracteres
			if (!alias.empty())
				alias.pop_back();
			return;
		}
		int c = ev.keyboard.unichar;
		if (c >= 'a' && c <= 'z')
			c -= 32;   // siempre en mayúsculas, usando codigo ascii
		if (c > 32 && c < 127 && alias.size() < 3)
			alias.push_back((char)c);
		return;
	}

	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) //evento que no se necesita en la pantalla sale
		return;

	if (botones[0].contiene(ev.mouse.x, ev.mouse.y)) //llamada al unico boton
		guardarYMostrar(pantalla);
}

void PantallaAlias::dibujar(ALLEGRO_FONT* fuente) { //dibujo principal
	float altoFuente = al_get_font_line_height(fuente);
	ALLEGRO_COLOR negro = al_map_rgb(0, 0, 0);

	al_draw_textf(fuente, negro, 725, 200, ALLEGRO_ALIGN_CENTER, "Puntuación: %d", puntos);
	al_draw_text(fuente, negro, 725, 260, ALLEGRO_ALIGN_CENTER, "Escribe tu alias de 3 caracteres"); // son 3 caracteres porque se ve mas retro

	al_draw_filled_rectangle(625, 340, 825, 420, al_map_rgb(255, 255, 255));
	al_draw_rectangle(625, 340, 825, 420, negro, 4);
	al_draw_textf(fuente, negro, 725, 380 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%s", alias.c_str());

	for (int i = 0; i < 1; i++) { //para un boton xd, por si hacia mas xd
		al_draw_filled_rectangle(botones[i].x1, botones[i].y1, botones[i].x2, botones[i].y2, al_map_rgb(0, 102, 204));
		al_draw_text(fuente, al_map_rgb(255, 255, 255), (botones[i].x1 + botones[i].x2) / 2, (botones[i].y1 + botones[i].y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, botones[i].texto.c_str());
		al_draw_rectangle(botones[i].x1, botones[i].y1, botones[i].x2, botones[i].y2, negro, 4);
	}
}