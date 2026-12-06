#include "PantallaJuegoAutomatico.h"
#include "PantallaMenu.h"

#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

PantallaJuegoAutomatico::PantallaJuegoAutomatico(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue) {
	calcularDisposicion(); //al iniciar hace los calculos de los tableros y lo necesario para generar un inicio aleatorio al momento
	restablecerMeta();
	generarInicioAleatorio();
}

void PantallaJuegoAutomatico::crearBotones(vector<boton>& lista, const vector<string>& textos) { //funcion extra para no escribir todo a mano y sean simetricos
	float anchoBoton = 200, altoBoton = 80, separacion = 40;
	float ancho = (float)al_get_display_width(display);
	float total = textos.size() * anchoBoton + (textos.size() - 1) * separacion;
	float x = (ancho - total) / 2;
	float y = origenY + 3 * lado + 80;

	for (const string& t : textos) {
		lista.push_back({ x, y, x + anchoBoton, y + altoBoton, t });
		x += anchoBoton + separacion;
	}
}

void PantallaJuegoAutomatico::calcularDisposicion() { //calculos para saber donde dibujar
	float ancho = (float)al_get_display_width(display);
	float alto = (float)al_get_display_height(display);
	float anchoTablero = 3 * lado;
	float separacion = 180;

	origenInicioX = (ancho - (2 * anchoTablero + separacion)) / 2; //donde se empiezan a dibujar los tableros
	origenMetaX = origenInicioX + anchoTablero + separacion;
	origenY = (alto - anchoTablero) / 2 - 60;

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) { //cada una de las fichas de los tableros
			inicio[i][j].x1 = origenInicioX + j * lado;
			inicio[i][j].y1 = origenY + i * lado;
			inicio[i][j].x2 = origenInicioX + (j + 1) * lado;
			inicio[i][j].y2 = origenY + (i + 1) * lado;

			meta[i][j].x1 = origenMetaX + j * lado;
			meta[i][j].y1 = origenY + i * lado;
			meta[i][j].x2 = origenMetaX + (j + 1) * lado;
			meta[i][j].y2 = origenY + (i + 1) * lado;
		}
	}

	crearBotones(botonesEdicion, { "Aleatorio", "Resolver", "Menu" }); //botones del menu edicion
	crearBotones(botonesSolucion, { "Anterior", "Siguiente", "Editar", "Menu" });// botones del menu solucion
}

void PantallaJuegoAutomatico::restablecerMeta() { // se convierte en tablero 1 2 3 4 5 6 7 8 9
	for (int i = 0; i < 9; i++) {
		meta[i / 3][i % 3].valor = (i + 1) % 9;
	}
}

void PantallaJuegoAutomatico::generarInicioAleatorio() { //para asegurar que es posible llegar a eso, se hacen 60 pasos aleatorios a partir de la meta
	int df[4] = { -1, 1, 0, 0 };
	int dc[4] = { 0, 0, -1, 1 }; //posiciones posibles alrededor

	do {
		int huecoF = 0, huecoC = 0;
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				inicio[i][j].valor = meta[i][j].valor; //se copea la meta
				if (meta[i][j].valor == 0) { //se guarda la posicion donde esta el hueco
					huecoF = i;
					huecoC = j;
				}
			}
		}

		int anterior = -1;
		for (int paso = 0; paso < 60; paso++) { // 60 pasos hacia atras
			int d = rand() % 4;
			if (anterior != -1 && d == (anterior ^ 1)) // ^ es un xor que ayuda a saber si se viene de esa posicion 
				continue;   // no deshacer el movimiento anterior

			int nf = huecoF + df[d]; //nuevos indices calculados con el rand
			int nc = huecoC + dc[d];
			if (nf < 0 || nf > 2 || nc < 0 || nc > 2) //si los indices estan fuera de los limites se salta
				continue;

			swap(inicio[huecoF][huecoC].valor, inicio[nf][nc].valor); //cambio entre los valores del hueco y la ficha aleatoria
			huecoF = nf; //nuevo lugar donde esta el hueco
			huecoC = nc;
			anterior = d;
		}
	} while (aEstado(inicio) == aEstado(meta)); //si queda igual se hace todo de nuevo
} // es un metodo distinto al anterior, es mas eficiente ya que el otro me parece que puede ser costoso

void PantallaJuegoAutomatico::quitarSeleccion() { //esto es para el momento de editar, cuando se toca alguna de las fichas
	selTablero = 0;
	selFila = -1;
	selCol = -1;
}

void PantallaJuegoAutomatico::seleccionarCelda(int tablero, int fila, int col) { // para mover en la edicion, es mas comodo
	if (selTablero == tablero) {
		if (selFila == fila && selCol == col) { //si se toca el mismo dos veces se quita la seleccion
			quitarSeleccion();
			return;
		}
		Ficha(*t)[3] = (tablero == 1) ? inicio : meta;
		swap(t[selFila][selCol].valor, t[fila][col].valor); //cambio de los dos numeros 
		quitarSeleccion();
	}
	else {
		selTablero = tablero; //si no hay nada seleccionado, se selecciona
		selFila = fila;
		selCol = col;
	}
}

void PantallaJuegoAutomatico::resolverPuzzle() { //hace llamadas a otras funciones ya existentes para hacer la simulacion
	Estado estadoInicio = aEstado(inicio);
	Estado estadoMeta = aEstado(meta);

	if (solucionador.resolver(estadoInicio, estadoMeta, camino)) {
		resuelto = true;
		pasoActual = 0;
		quitarSeleccion();
	}
	else {
		al_show_native_message_box(display, "Sin solución", "No existe solución", "Con ese inicio y esa meta no se puede resolver. Cambia alguna ficha o genera un inicio aleatorio.", NULL, ALLEGRO_MESSAGEBOX_WARN);
	}
} //se llama al dar clic al boton correspondiente

void PantallaJuegoAutomatico::volverAlMenu(Pantalla*& pantalla) {
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}

void PantallaJuegoAutomatico::dibujarCelda(const Ficha& zona, int valor, bool seleccionada, ALLEGRO_FONT* fuente) { //solo dibujos
	float altoFuente = al_get_font_line_height(fuente); //dibuja celdas por separado

	if (valor != 0) {
		al_draw_filled_rectangle(zona.x1, zona.y1, zona.x2, zona.y2, al_map_rgb(102, 51, 0));
		al_draw_textf(fuente, al_map_rgb(255, 240, 200),
			(zona.x1 + zona.x2) / 2, (zona.y1 + zona.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, "%d", valor);
	}
	else {
		al_draw_filled_rectangle(zona.x1, zona.y1, zona.x2, zona.y2, al_map_rgb(40, 20, 0));
	}

	if (seleccionada)
		al_draw_rectangle(zona.x1, zona.y1, zona.x2, zona.y2, al_map_rgb(255, 200, 0), 8);
	else
		al_draw_rectangle(zona.x1, zona.y1, zona.x2, zona.y2, al_map_rgb(0, 0, 0), 4);
}

void PantallaJuegoAutomatico::evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) { //calcula todos los eventos para botones
	if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) return;

	vector<boton>& botones = resuelto ? botonesSolucion : botonesEdicion; //solo tiene las acciones de cada boton, utilizando las funciones que ya vimos
	for (auto b : botones) {
		if (b.contiene(ev.mouse.x, ev.mouse.y)) {
			if (b.texto == "Menu") {
				volverAlMenu(pantalla);
				return;
			}
			else if (b.texto == "Aleatorio") {
				generarInicioAleatorio();
				quitarSeleccion();
			}
			else if (b.texto == "Resolver") {
				resolverPuzzle();
			}
			else if (b.texto == "Anterior") {
				if (pasoActual > 0) pasoActual--;
			}
			else if (b.texto == "Siguiente") {
				if (pasoActual < (int)camino.size() - 1) pasoActual++;
			}
			else if (b.texto == "Editar") {
				resuelto = false;
				camino.clear();
				pasoActual = 0;
			}
			return;
		}
	}

	// para editar
	if (!resuelto) {
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				if (inicio[i][j].contiene(ev.mouse.x, ev.mouse.y)) { //revisa si se hizo clic en alguno de los tableros para editarlos, solo funciona dentro de editar
					seleccionarCelda(1, i, j);
					return;
				}
				if (meta[i][j].contiene(ev.mouse.x, ev.mouse.y)) {
					seleccionarCelda(2, i, j);
					return;
				}
			}
		}
	}
}

void PantallaJuegoAutomatico::dibujar(ALLEGRO_FONT* fuente) { //dibujo principal de la pagina
	float altoFuente = al_get_font_line_height(fuente);
	float centroInicio = origenInicioX + 1.5f * lado;
	float centroMeta = origenMetaX + 1.5f * lado;
	float yTitulo = origenY - altoFuente - 20;

	// Títulos de cada tablero
	if (resuelto)
		al_draw_textf(fuente, al_map_rgb(0, 0, 0), centroInicio, yTitulo, ALLEGRO_ALIGN_CENTER, "Paso %d de %d", pasoActual, (int)camino.size() - 1); //paso actual de n que hay
	else
		al_draw_text(fuente, al_map_rgb(0, 0, 0), centroInicio, yTitulo, ALLEGRO_ALIGN_CENTER, "Inicio");
	al_draw_text(fuente, al_map_rgb(0, 0, 0), centroMeta, yTitulo, ALLEGRO_ALIGN_CENTER, "Meta");

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) { //dibujos
			int valorInicio = resuelto ? camino[pasoActual].c[i * 3 + j] : inicio[i][j].valor;
			bool selInicio = (!resuelto && selTablero == 1 && selFila == i && selCol == j);
			bool selMeta = (!resuelto && selTablero == 2 && selFila == i && selCol == j);

			dibujarCelda(inicio[i][j], valorInicio, selInicio, fuente);
			dibujarCelda(meta[i][j], meta[i][j].valor, selMeta, fuente);
		}
	}

	// Botones del modo actual
	const vector<boton>& botones = resuelto ? botonesSolucion : botonesEdicion;
	for (auto b : botones) {
		al_draw_filled_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 102, 204));
		al_draw_text(fuente, al_map_rgb(255, 255, 255), (b.x1 + b.x2) / 2, (b.y1 + b.y2) / 2 - altoFuente / 2, ALLEGRO_ALIGN_CENTER, b.texto.c_str());
		al_draw_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 0, 0), 4);
	}

	// Instrucciones
	float yTexto = origenY + 3 * lado + 80 + 80 + 30;
	float centroPantalla = (centroInicio + centroMeta) / 2;
	if (resuelto)
		al_draw_text(fuente, al_map_rgb(60, 60, 60), centroPantalla, yTexto, ALLEGRO_ALIGN_CENTER, "Usa Anterior y Siguiente para ver la solución");
	else
		al_draw_text(fuente, al_map_rgb(60, 60, 60), centroPantalla, yTexto, ALLEGRO_ALIGN_CENTER, "Haz clic en dos fichas de un mismo tablero");
}