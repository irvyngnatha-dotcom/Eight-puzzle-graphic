#pragma once

#include <string>
#include <vector>

#include "Pantalla.h"
#include "Estructuras.h"
#include "Estado.h"
#include "SolucionadorA.h"

class PantallaJuegoAutomatico : public Pantalla {
private:
	/* Variables para el tableroy dibujo  */
	Ficha inicio[3][3];
	Ficha meta[3][3];
	float lado = 120;
	float origenInicioX = 0;
	float origenMetaX = 0;
	float origenY = 0;

	SolucionadorA solucionador;
	std::vector<Estado> camino;
	int pasoActual = 0;
	bool resuelto = false;

	int selTablero = 0;
	int selFila = -1;
	int selCol = -1;

	std::vector<boton> botonesEdicion;
	std::vector<boton> botonesSolucion;

	void crearBotones(std::vector<boton>& lista, const std::vector<std::string>& textos); //funcion extra para no escribir todo a mano y sean simetricos
	void calcularDisposicion(); //calculos para saber donde dibujar
	void restablecerMeta(); // se convierte en tablero 1 2 3 4 5 6 7 8 9
	void generarInicioAleatorio(); //para asegurar que es posible llegar a eso, se hacen 60 pasos aleatorios a partir de la meta
	void quitarSeleccion(); //esto es para el momento de editar, cuando se toca alguna de las fichas
	void seleccionarCelda(int tablero, int fila, int col); // para mover en la edicion, es mas comodo
	void resolverPuzzle(); //hace llamadas a otras funciones ya existentes para hacer la simulacion
	void volverAlMenu(Pantalla*& pantalla);
	void dibujarCelda(const Ficha& zona, int valor, bool seleccionada, ALLEGRO_FONT* fuente); //solo dibujos

public:
	PantallaJuegoAutomatico(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue);

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override; //calcula todos los eventos para botones
	void dibujar(ALLEGRO_FONT* fuente) override; //dibujo principal de la pagina
};