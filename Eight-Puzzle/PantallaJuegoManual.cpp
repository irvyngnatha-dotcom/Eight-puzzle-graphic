#include "PantallaJuegoManual.h"
#include "PantallaMenu.h"
#include "PantallaAlias.h"
#include "SolucionadorA.h"
#include "Estado.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>

#include <string>
#include <algorithm>

using namespace std;

PantallaJuegoManual::PantallaJuegoManual(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo, const int* objetivo) : Pantalla(display, event_queue), porTiempo(porTiempo) {
	if (objetivo)
		for (int i = 0; i < 9; i++)
			tableroFinal[i / 3][i % 3] = objetivo[i]; //asiganamos...
	calcularZonasClic();
	nuevoJuego();
}

int PantallaJuegoManual::segundosRestantes() const { // usamos esta funcion para usar el tiempo del sistema
	int transcurridos = (int)(al_get_time() - tiempoInicio);
	return max(0, limiteSegundos - transcurridos);
}

void PantallaJuegoManual::calcularZonasClic() { // Para saber si se ha tocado alguna de las fichas
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			tablero[i][j].x1 = origenX + j * lado;
			tablero[i][j].y1 = origenY + i * lado;
			tablero[i][j].x2 = origenX + (j + 1) * lado;
			tablero[i][j].y2 = origenY + (i + 1) * lado;
		}
	}
}

bool PantallaJuegoManual::esResoluble() {
	int lista[9], meta[9], n = 0, m = 0;
	for (int i = 0; i < 3; i++) { //guardamos las posiciones del tablero actual con el deseado en listas para las comparaciones
		for (int j = 0; j < 3; j++) { //utilizar las matrices seria complicado
			if (tablero[i][j].valor != 0) lista[n++] = tablero[i][j].valor;
			if (tableroFinal[i][j] != 0) meta[m++] = tableroFinal[i][j];
		}
	}

	int invTablero = 0, invMeta = 0; //comprueba que ambos tengan la misma paridad, eso hace que sea posible resolverlo
	for (int a = 0; a < 8; a++) {
		for (int b = a + 1; b < 8; b++) {
			if (lista[a] > lista[b]) invTablero++; //toma el la cantidad de numeros pegados que estan invertidos y los compara
			if (meta[a] > meta[b]) invMeta++; // si el numero total de ambos es par o impar, es resoluble, pero si son diferentes no
		}
	}
	return invTablero % 2 == invMeta % 2;
}

bool PantallaJuegoManual::esMeta() { // compara cada posicion con la deseada, regresa true si son iguales
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			if (tablero[i][j].valor != tableroFinal[i][j]) return false;
	return true;
}

void PantallaJuegoManual::nuevoJuego() { // crea un nuevo juego y reinicia variables
	int aux = 0;
	bool repetido = false;
	puntuacion = 1000;
	tiempoInicio = al_get_time();

	do {
		for (int i = 0; i < 3; i++) { //pone todas las posiciones en un valor que no sirve
			for (int j = 0; j < 3; j++) {
				tablero[i][j].valor = -1;
			}
		}
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) { //por cada posicion busca numero faltante
				do {
					aux = rand() % 9; // aleatorio, puede fallar mucho en encontrar alguno que no este
					repetido = false;
					for (int k = 0; k < 3 && !repetido; k++) { //si existe el numero sale y genera uno nuevo
						for (int l = 0; l < 3; l++) {
							if (tablero[k][l].valor == aux) {
								repetido = true;
								break;
							}
						}
					}
				} while (repetido); //no debe de repetirse para asignarse

				tablero[i][j].valor = aux; // si es un valor que aun falta lo asigna
			}
		}
	} while (!esResoluble() || esMeta()); // usamos los anteriores
}

void PantallaJuegoManual::intentarMover(int fila, int col, Pantalla*& pantalla) { //se asegura que un movimiento sea posible hacer segun la ficha que se toco
	//recibe fila y columna de una ficha que se quiere mover y se mueve si el hueco esta al lado
	if (tablero[fila][col].valor == 0) return;

	int df[4] = { -1, 1, 0, 0 };   // df se refiere a delta fila, es para calcular posicion del valor dentro de la matriz y no salga de los bordes
	int dc[4] = { 0, 0, -1, 1 };  // dc delta columna, igual
	//es como decir, sirve para revisar que los movimientos sean posibles

	for (int d = 0; d < 4; d++) {
		int nf = fila + df[d];
		int nc = col + dc[d]; //estas sumas comparan en cada ciclo las posiciones posibles intercambiables con el hueco

		if (nf < 0 || nf > 2 || nc < 0 || nc > 2) continue; //si una esta fuera de posicion, la ignora

		if (tablero[nf][nc].valor == 0) { //si encuentra el hueco en una de estas, intercambia
			tablero[nf][nc].valor = tablero[fila][col].valor;
			tablero[fila][col].valor = 0;

			puntuacion = max(0, puntuacion - 15); // calcula puntuacion actual
			for (int i = 0; i < 3; i++) {
				for (int j = 0; j < 3; j++) {
					if (tablero[i][j].valor != tableroFinal[i][j]) { //compara todas las posiciones para saber si se encontró la solucion
						return;
					}
				}
			}

			if (porTiempo) puntuacion += 10 * segundosRestantes(); // modo por tiempo (nivel 2)
			ALLEGRO_FONT* fuente = al_load_ttf_font("fuente1.ttf", 24, 0);
			if (fuente) {
				pantalla->dibujar(fuente);
				al_flip_display(); //se dibuja antes de la nueva pantalla para verse bien
				al_destroy_font(fuente); // se alcanza a ver por la alerta con el cuadro flotante
			}
			winner(pantalla); //pantalla de absoluto ganador
			return;
		}
	}
}

void PantallaJuegoManual::winner(Pantalla*& pantalla) { // crea un mensaje para decir que ganaste
	al_show_native_message_box(display, "¡Felicidades!", "Has ganado", "¡Has completado el puzzle!", NULL, ALLEGRO_MESSAGEBOX_WARN);

	// despues de ganar se pide un alias para guardar puntos
	Pantalla* nueva = new PantallaAlias(display, event_queue, puntuacion); //llama a la pantalla de alias obligatoriamente
	Pantalla* aux = pantalla;
	pantalla = nueva;
	delete aux;
}

void PantallaJuegoManual::tiempoAgotado(Pantalla*& pantalla) { //al igual que winner, da un mensaje, necesitan aca porque llaman a menu o algo diferente
	al_show_native_message_box(display, "Tiempo agotado", "Se acabó el tiempo", "GG no diff.", NULL, ALLEGRO_MESSAGEBOX_WARN);

	Pantalla* nueva = new PantallaMenu(display, event_queue);
	Pantalla* aux = pantalla;
	pantalla = nueva;
	delete aux;
}

void PantallaJuegoManual::sugerirMovimiento() {
	SolucionadorA solucionador;
	vector<Estado> camino;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			solucion[i][j] = tablero[i][j];
			solucion[i][j].valor = tableroFinal[i][j];
		}
	}

	if (!solucionador.resolver(aEstado(tablero), aEstado(solucion), camino) || camino.size() < 2) //salida si no hay solucion, no deberia pasar que literalmente se hacen confirmaciones antes
		return;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) { //se busca el movimiento que seguiria segun el estado actual, utilizando el valor de la ficha
			if (tablero[i][j].valor != camino[1].c[i * 3 + j] && camino[1].c[i * 3 + j] != 0) {
				string mensaje = "Intenta mover la ficha con numero " + to_string(camino[1].c[i * 3 + j]);
				al_show_native_message_box(display, "Sugerencia", "Sugerencia de movimiento", mensaje.c_str(), NULL, ALLEGRO_MESSAGEBOX_WARN);
				return;
			}
		}
	}
}

void PantallaJuegoManual::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) {
	if (ev.type == ALLEGRO_EVENT_TIMER) {
		if (porTiempo && segundosRestantes() <= 0)
			tiempoAgotado(pantalla); //si el timer llega a 0 se termina el juego, solo salen estos si es el nivel 2
		return;
	}
	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) //eventos que no se necesitan fuera
		return;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (tablero[i][j].contiene(ev.mouse.x, ev.mouse.y)) {
				intentarMover(i, j, pantalla); //si el clic es en una casilla, se intenta mover si esta el hueco cerca
				return;
			}
		}
	}

	for (int i = 0; i < 3; i++) {
		if (!juegoManual[i].contiene(ev.mouse.x, ev.mouse.y)) //botones del modo
			continue;

		if (juegoManual[i].texto == "Nuevo juego") {
			nuevoJuego();
		}
		else if (juegoManual[i].texto == "Sugerir movimiento") {
			sugerirMovimiento();
		}
		else if (juegoManual[i].texto == "Menu ") {
			Pantalla* aux = pantalla;
			pantalla = new PantallaMenu(display, event_queue);
			delete aux;
		}
		return;
	}
}

void PantallaJuegoManual::dibujar(ALLEGRO_FONT* fuente) { // dibuja toda la pantalla del juego
	float altoFuente = al_get_font_line_height(fuente);

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			const Ficha& f = tablero[i][j]; //toma cada ficha por separado

			if (f.valor != 0) {
				al_draw_filled_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(102, 51, 0)); //dibuja un rectangulo con las coordenadas de esta
				al_draw_textf(fuente, al_map_rgb(255, 240, 200), (f.x1 + f.x2) / 2, (f.y1 + f.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%d", f.valor); // el numero de la ficha
			}
			else {
				al_draw_filled_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(40, 20, 0)); //si es el hueco solo el rectangulo y de otro color
			}

			al_draw_rectangle(f.x1, f.y1, f.x2, f.y2, al_map_rgb(0, 0, 0), 4); //bordes negros

		}
		al_draw_filled_rectangle(juegoManual[i].x1, juegoManual[i].y1, juegoManual[i].x2, juegoManual[i].y2, al_map_rgb(0, 102, 204)); //botones del modo, se dibujan dentro del ciclo ya que son 3 y ahorramos espacio
		al_draw_textf(fuente, al_map_rgb(255, 255, 255), (juegoManual[i].x1 + juegoManual[i].x2) / 2, (juegoManual[i].y1 + juegoManual[i].y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%s", juegoManual[i].texto.c_str());
	}

	al_draw_filled_rectangle(1300, 350, 1600, 450, al_map_rgb(0, 102, 204)); //dos lineas para el recuadro con la puntuacion
	al_draw_textf(fuente, al_map_rgb(255, 255, 255), 1450, 350 + (100 - altoFuente) / 2, ALLEGRO_ALIGN_CENTER, "Puntuación: %d", puntuacion);

	if (porTiempo) { // pantalla de tiempo si se juega en nivel 2
		al_draw_filled_rectangle(1300, 220, 1600, 320, al_map_rgb(0, 102, 204)); //si es por tiempo otro mas con el tiempo
		al_draw_textf(fuente, al_map_rgb(255, 255, 255), 1450, 220 + (100 - altoFuente) / 2, ALLEGRO_ALIGN_CENTER, "Tiempo: %d s", segundosRestantes());
	}

	/* paar no olvidar el objetivo */
	al_draw_text(fuente, al_map_rgb(0, 0, 0), 450, 350 - altoFuente - 10, ALLEGRO_ALIGN_CENTER, "Objetivo");
	for (int i = 0; i < 3; i++) { //al igual que arriba, se dibuja un tablero mas con la solucion
		for (int j = 0; j < 3; j++) { //se agregó despues, ya que nos pidio poder cambiar la meta
			float x = 360 + j * 60, y = 350 + i * 60; // son cuentas para saber donde inicia y multiplicaciones que cambian segun que recuadro se dibujara
			int v = tableroFinal[i][j];
			al_draw_filled_rectangle(x, y, x + 60, y + 60, v != 0 ? al_map_rgb(102, 51, 0) : al_map_rgb(40, 20, 0));
			if (v != 0)
				al_draw_textf(fuente, al_map_rgb(255, 240, 200), x + 30, y + 30 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%d", v);
			al_draw_rectangle(x, y, x + 60, y + 60, al_map_rgb(0, 0, 0), 2);
		}
	}
}