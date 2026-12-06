#include "PantallaPuntuaciones.h"
#include "PantallaMenu.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

using namespace std;

PantallaPuntuaciones::PantallaPuntuaciones(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue) {
	GestorPuntuaciones gestor; //se utilizan los metodos de la clase para el gestor de puntuaciones
	registros = gestor.ordenadas(); //se ordenan para mostrarse
}

void PantallaPuntuaciones::volverAlMenu(Pantalla*& pantalla) {
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}

void PantallaPuntuaciones::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) {
	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) return; //si es un eevento diferente a clic sale

	if (botonMenu.contiene(ev.mouse.x, ev.mouse.y)) //el unico boton si se toca regresa al menu
		volverAlMenu(pantalla);
}

void PantallaPuntuaciones::dibujar(ALLEGRO_FONT* fuente) {
	float altoFuente = al_get_font_line_height(fuente);
	ALLEGRO_COLOR negro = al_map_rgb(0, 0, 0); //guardamos en una variable el color para hacerlo mas legible, deberia haberlo hecho antes para los otros menu

	al_draw_text(fuente, negro, 725, 150, ALLEGRO_ALIGN_CENTER, "Puntuaciones");
	al_draw_text(fuente, negro, 560, 230, ALLEGRO_ALIGN_LEFT, "Pos");
	al_draw_text(fuente, negro, 660, 230, ALLEGRO_ALIGN_LEFT, "Alias");
	al_draw_text(fuente, negro, 800, 230, ALLEGRO_ALIGN_LEFT, "Puntos");
	al_draw_text(fuente, negro, 950, 230, ALLEGRO_ALIGN_LEFT, "Fecha");

	// solo muestra 10 por espacio, pero el archivo los conserva. Limitado por espacio y/o estetica
	for (int i = 0; i < (int)registros.size() && i < 10; i++) {
		float y = 290 + i * 45;
		al_draw_textf(fuente, negro, 560, y, ALLEGRO_ALIGN_LEFT, "%d", i + 1);
		al_draw_textf(fuente, negro, 660, y, ALLEGRO_ALIGN_LEFT, "%s", registros[i].alias);
		al_draw_textf(fuente, negro, 800, y, ALLEGRO_ALIGN_LEFT, "%d", registros[i].puntos);
		al_draw_textf(fuente, negro, 950, y, ALLEGRO_ALIGN_LEFT, "%s", registros[i].fecha);
	}

	al_draw_filled_rectangle(botonMenu.x1, botonMenu.y1, botonMenu.x2, botonMenu.y2, al_map_rgb(0, 102, 204)); //dibujo del boton de salida
	al_draw_text(fuente, al_map_rgb(255, 255, 255), (botonMenu.x1 + botonMenu.x2) / 2, (botonMenu.y1 + botonMenu.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, botonMenu.texto.c_str());
	al_draw_rectangle(botonMenu.x1, botonMenu.y1, botonMenu.x2, botonMenu.y2, negro, 4);
}