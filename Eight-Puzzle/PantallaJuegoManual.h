#pragma once

#include "Pantalla.h"
#include "Estructuras.h"

class PantallaJuegoManual : public Pantalla {
private:
	/* Variables para dibujar objetos, simularlos, etc */
	Ficha tablero[3][3];
	int tableroFinal[3][3] = { { 1, 2, 3 },{ 4, 5, 6 },{ 7, 8, 0 } };
	Ficha solucion[3][3];
	float lado = 150;
	float origenX = 700;
	float origenY = 350;
	int puntuacion = 1000;

	/* Para el nivel por tiempo (2) */
	bool porTiempo;
	int limiteSegundos = 120;
	double tiempoInicio = 0;

	int segundosRestantes() const; // usamos esta funcion para usar el tiempo del sistema

	void tiempoAgotado(Pantalla*& pantalla);
	void sugerirMovimiento();

	boton juegoManual[3] = { //botones para nivel 1
		{ 1300, 500, 1600, 600, "Sugerir movimiento" },
		{ 1300, 650, 1600, 750, "Nuevo juego" },
		{ 1300, 800, 1600, 900, "Menu " }
	};

	void calcularZonasClic(); // Para saber si se ha tocado alguna de las fichas
	bool esResoluble();
	bool esMeta(); // compara cada posicion con la deseada, regresa true si son iguales
	void nuevoJuego(); // crea un nuevo juego y reinicia variables
	void winner(Pantalla*& pantalla); //al final...
	void intentarMover(int fila, int col, Pantalla*& pantalla); //se asegura que un movimiento sea posible hacer segun la ficha que se toco

public:
	PantallaJuegoManual(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo = false, const int* objetivo = nullptr);

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override;
	void dibujar(ALLEGRO_FONT* fuente) override; // dibuja toda la pantalla del juego
};