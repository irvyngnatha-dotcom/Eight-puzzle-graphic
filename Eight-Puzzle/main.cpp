/*  PROYECTO DE EIGHT PUZZLE  */

#define _CRT_SECURE_NO_WARNINGS //para error por fopen

#include <allegro5/allegro.h>
#include <allegro5/utf8.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include  <allegro5/allegro_native_dialog.h>

#include <iostream>
#include <string>
#include <time.h>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

struct boton { //estructura de boton con elementos necesarios
	float x1, y1, x2, y2;
	string texto;

	bool contiene(float x, float y) const {
		return x >= x1 && x <= x2 && y >= y1 && y <= y2;
	}
};
struct Ficha { //casi igual a boton pero con int
	int valor;
	float x1, y1, x2, y2;

	bool contiene(float x, float y) const {
		return x >= x1 && x <= x2 && y >= y1 && y <= y2;
	}
};


class Pantalla { // contiene el display y cola de eventos compartidas entre pantallas
protected:
	ALLEGRO_DISPLAY* display;
	ALLEGRO_EVENT_QUEUE* event_queue;

public:
	Pantalla(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : display(display), event_queue(event_queue) {}
	ALLEGRO_DISPLAY* getDisplay() { return display; }
	ALLEGRO_EVENT_QUEUE* getEventQueue() { return event_queue; }
	virtual ~Pantalla() = default;
	virtual void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) = 0;
	virtual void dibujar(ALLEGRO_FONT* fuente) = 0;
};



struct Registro { // Para las puntuaciones
	char alias[4];   // 3 caracteres + '\0'
	char fecha[11];  // dd/mm/aaaa + '\0'
	int puntos;
};

class GestorPuntuaciones {
private:
	const char* nombreArchivo = "puntuaciones.dat";
	void asignarFecha(Registro& r) const {
		time_t ahora = time(NULL);
		char texto[11];
		strftime(texto, sizeof(texto), "%d/%m/%Y", localtime(&ahora)); //guardamos la hora actual del sistema con localtime y los espacios / / / dentro de texto
		for (int i = 0; i < 11; i++)
			r.fecha[i] = texto[i]; //grabamos en el registro
	}

public:

	vector<Registro> cargar() const { // Guarda todos los registros en un vector de la estructura
		vector<Registro> lista;
		ALLEGRO_FILE* archivo = al_fopen(nombreArchivo, "rb"); //se abre el archivo en lectura binaria
		if (!archivo) return lista;

		Registro r;
		while (al_fread(archivo, &r, sizeof(Registro)) == sizeof(Registro)) { //lecctura de todas las estructuras dentro del archivo
			r.alias[3] = '\0';
			r.fecha[10] = '\0'; //se asignan los finales de las cadenas, sino puede tener mal comportamiento
			lista.push_back(r); //se guarda en un vector
		}
		al_fclose(archivo);
		return lista; //se regresa el vector con los registros
	}

	bool guardar(const vector<Registro>& lista) const { //se crea o inicia de 0 un archivo para escribir todos los registros incluyendo si se agregó uno nuevo
		ALLEGRO_FILE* archivo = al_fopen(nombreArchivo, "wb"); //se crea el archivo binario o se borra e inicia de cero
		if (!archivo) return false;

		for (const Registro& r : lista)  //por cada registro en el vector se guarda la estructura en el archivo
			al_fwrite(archivo, &r, sizeof(Registro));
		al_fclose(archivo);
		return true; //regresa true si fue exitoso
	}

	// Suma los puntos al jugador si ya existe o crea nuevo registro
	bool registrarPuntos(const string& alias, int puntos) const {
		vector<Registro> lista = cargar(); // se cargan todos los registros en un vector

		bool encontrado = false;
		for (Registro& r : lista) { //busqueda de un alias dentro del vector
			if (string(r.alias) == alias) {
				r.puntos += puntos;
				asignarFecha(r);
				encontrado = true;
			}
		} //busca y suma si lo encuentra, evita que se repita el mismo siempre, aunque premia a quien juega más

		if (!encontrado) {
			Registro nuevo = {};
			for (int i = 0; i < 3 && i < (int)alias.size(); i++)
				nuevo.alias[i] = alias[i]; //se guarda el alias en nuevo
			nuevo.puntos = puntos;//puntos
			asignarFecha(nuevo); //se utiliza funcion de atras
			lista.push_back(nuevo); //se hace el push al vector como nuevo registro
		}
		return guardar(lista); //se llama la funcion para grabar en el archivo
	}

	// Ordenamos para verlo mejor
	vector<Registro> ordenadas() const {
		vector<Registro> lista = cargar();
		sort(lista.begin(), lista.end(), [](const Registro& a, const Registro& b) { //ordenamiento para verlo en descendente
			return a.puntos > b.puntos;
			});
		return lista;
	}
};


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

	int segundosRestantes() const { // usamos esta funcion para usar el tiempo del sistema
		int transcurridos = (int)(al_get_time() - tiempoInicio);
		return max(0, limiteSegundos - transcurridos);
	}

	void tiempoAgotado(Pantalla*& pantalla);
	void sugerirMovimiento();

	boton juegoManual[3] = { //botones para nivel 1
		{ 1300, 500, 1600, 600, "Sugerir movimiento" },
		{ 1300, 650, 1600, 750, "Nuevo juego" },
		{ 1300, 800, 1600, 900, "Menu " }
	};


	void calcularZonasClic() { // Para saber si se ha tocado alguna de las fichas
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				tablero[i][j].x1 = origenX + j * lado;
				tablero[i][j].y1 = origenY + i * lado;
				tablero[i][j].x2 = origenX + (j + 1) * lado;
				tablero[i][j].y2 = origenY + (i + 1) * lado;
			}
		}
	}

	bool esResoluble() {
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

	bool esMeta() { // compara cada posicion con la deseada, regresa true si son iguales
		for (int i = 0; i < 3; i++)
			for (int j = 0; j < 3; j++)
				if (tablero[i][j].valor != tableroFinal[i][j]) return false;
		return true;
	}

	void nuevoJuego() { // crea un nuevo juego y reinicia variables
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
	void winner(Pantalla*& pantalla); //al final...

	void intentarMover(int fila, int col, Pantalla*& pantalla) { //se asegura que un movimiento sea posible hacer segun la ficha que se toco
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

public:
	PantallaJuegoManual(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo = false, const int* objetivo = nullptr) : Pantalla(display, event_queue), porTiempo(porTiempo) {
		if (objetivo)
			for (int i = 0; i < 9; i++)
				tableroFinal[i / 3][i % 3] = objetivo[i]; //asiganamos...
		calcularZonasClic();
		nuevoJuego();
	}

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override;

	void dibujar(ALLEGRO_FONT* fuente) override { // dibuja toda la pantalla del juego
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
};

struct Estado { //estado del tablero actual
	int c[9]; //es como una lista en lugar de una matriz

	bool operator==(const Estado& otro) const { //sobrecargado para revisar si son iguales o no
		for (int i = 0; i < 9; i++)
			if (c[i] != otro.c[i]) return false;
		return true;
	}
};

class SolucionadorA { // algoritmo que fue encargado
private:
	struct Nodo {
		Estado estado;
		int g;           // movimientos realizados desde el inicio
		int h;           // distancia Manhattan a la meta
		int padre;       // índice del nodo padre 
	};

	struct Entrada {
		int f;     // f(n) = g(n) + h(n)
		int h;
		int idx;
	};

	struct MayorPrioridad { // para priority queue
		bool operator()(const Entrada& a, const Entrada& b) const { //sobrecarga para determinar cual es una mejor obcion dentro de la cola de prioridad
			if (a.f != b.f) return a.f > b.f;
			return a.h > b.h;
		}
	};

	int posMeta[9] = {};

	int absoluto(int x) const { // es util para la distancia Manhattan
		return x < 0 ? -x : x;
	}

	int distanciaManhattan(const Estado& e) const { //suma de las distancias pa
		int suma = 0;
		for (int i = 0; i < 9; i++) {
			if (e.c[i] == 0) continue;   // el hueco no cuenta
			int destino = posMeta[e.c[i]];
			suma += absoluto(i / 3 - destino / 3) + absoluto(i % 3 - destino % 3); //cuentas para sacar sumas
		}
		return suma;
	}

	// Número único (0 a 362879) de cada permutación, sirve de índice en la tabla de visitados
	int rango(const Estado& e) const {
		int factorial[9] = { 40320, 5040, 720, 120, 24, 6, 2, 1, 1 };   // (8-i)!
		int resultado = 0;
		for (int i = 0; i < 9; i++) {
			int menores = 0;   // cuántas fichas a la derecha son menores que e.c[i]
			for (int j = i + 1; j < 9; j++)
				if (e.c[j] < e.c[i]) 
					menores++;
			resultado += menores * factorial[i];
		} //hace un indice que nunca se repite, cada tablero genera uno unico, ya que existen 9! diferentes posibles
		return resultado;
	}

	int inversiones(const Estado& e) const {
		int total = 0;
		for (int a = 0; a < 9; a++) {
			if (e.c[a] == 0) 
				continue;
			for (int b = a + 1; b < 9; b++)
				if (e.c[b] != 0 && e.c[a] > e.c[b]) 
					total++; //hace una cuenta de cuantos numeros pegados estan invertidos en orden, ej. 6 7 estan bien, pero 7 6 estan invertidos, por lo que total se incrementa
		}
		return total; // hicimos lo mismo anteriormente para calcular si es posible llegar a un estado desde un inicio
	}

public:
	bool tienenSolucion(const Estado& inicio, const Estado& meta) const { //basicamente la misma funcion divida en dos que la otra clase, pero es para esta clase
		return inversiones(inicio) % 2 == inversiones(meta) % 2;
	}

	bool resolver(const Estado& inicio, const Estado& metaDeseada, vector<Estado>& camino) { //funcion principal del algoritmo
		camino.clear();
		if (!tienenSolucion(inicio, metaDeseada)) return false; //no se pueden resolver

		for (int i = 0; i < 9; i++) 
			posMeta[metaDeseada.c[i]] = i; //guardamos la meta deseada 

		const int SIN_VISITAR = 1000000;
		vector<Nodo> nodos;                          // todos los nodos generados (el árbol)
		vector<int> mejorG(362880, SIN_VISITAR);     // mejor g conocido de cada estado (9! posiciones)
		priority_queue<Entrada, vector<Entrada>, MayorPrioridad> abierta;   // cola de prioridad por f

		int df[4] = { -1, 1, 0, 0 };   //mismo metodo que vimos anteriormente
		int dc[4] = { 0, 0, -1, 1 };  //son para cada lado que puede haber de está

		int hInicial = distanciaManhattan(inicio); //distancia manhattan con la que se inicio
		nodos.push_back({ inicio, 0, hInicial, -1 }); //raiz del arbol
		mejorG[rango(inicio)] = 0;
		abierta.push({ hInicial, hInicial, 0 });

		while (!abierta.empty()) {
			int idx = abierta.top().idx;
			abierta.pop();
			Nodo actual = nodos[idx];   // copia, porque push_back puede mover el vector

			if (actual.g > mejorG[rango(actual.estado)]) continue; //si no es mejor salta el estado

			// comparacion si es el estado deseado
			if (actual.estado == metaDeseada) {
				for (int i = idx; i != -1; i = nodos[i].padre)
					camino.push_back(nodos[i].estado); //crea el camino en reversa desde la meta deseada
				reverse(camino.begin(), camino.end()); //la voltea para que sea un camino lineal
				return true; //sale de la funcion y confirma que se resolvio
			}

			// un hijo por cada ficha al lado del hueco
			int hueco = 0;
			for (int i = 0; i < 9; i++)
				if (actual.estado.c[i] == 0) //se gaurda la posicion donde esta el hueco
					hueco = i;
			int fila = hueco / 3, col = hueco % 3; //para guardar lugar

			for (int d = 0; d < 4; d++) {
				int nf = fila + df[d];
				int nc = col + dc[d];
				if (nf < 0 || nf > 2 || nc < 0 || nc > 2) //si sale de los bordes se ignora
					continue;

				Estado hijo = actual.estado;
				swap(hijo.c[hueco], hijo.c[nf * 3 + nc]); //intercambio del hueco con una posicion

				int g = actual.g + 1; //movimientos hasta ahora
				int r = rango(hijo); 
				if (mejorG[r] <= g) 
					continue;   // ya visitado con igual o mejor costo

				mejorG[r] = g;
				int h = distanciaManhattan(hijo); //calculo de la distancia del nuevo nodo
				nodos.push_back({ hijo, g, h, idx }); //se guarda en el arbol general de nodos 
				abierta.push({ g + h, h, (int)nodos.size() - 1 }); //se guarda el nodo dentro de la lista de prioridad
			}
		}
		return false;   // se agotaron los nodos sin llegar a la meta, no deberia de ocurrir pero existe por si acaso
	}
};
Estado aEstado(Ficha t[3][3]) { //conversion de matriz a lista
	Estado e;
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			e.c[i * 3 + j] = t[i][j].valor;
	return e;
}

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
	vector<Estado> camino;
	int pasoActual = 0;
	bool resuelto = false;

	int selTablero = 0;
	int selFila = -1;
	int selCol = -1;

	vector<boton> botonesEdicion;
	vector<boton> botonesSolucion;


	void crearBotones(vector<boton>& lista, const vector<string>& textos) { //funcion extra para no escribir todo a mano y sean simetricos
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

	void calcularDisposicion() { //calculos para saber donde dibujar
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

	void restablecerMeta() { // se convierte en tablero 1 2 3 4 5 6 7 8 9
		for (int i = 0; i < 9; i++) {
			meta[i / 3][i % 3].valor = (i + 1) % 9;
		}
	}


	void generarInicioAleatorio() { //para asegurar que es posible llegar a eso, se hacen 60 pasos aleatorios a partir de la meta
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

	void quitarSeleccion() { //esto es para el momento de editar, cuando se toca alguna de las fichas
		selTablero = 0;
		selFila = -1;
		selCol = -1;
	}

	void seleccionarCelda(int tablero, int fila, int col) { // para mover en la edicion, es mas comodo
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

	void resolverPuzzle() { //hace llamadas a otras funciones ya existentes para hacer la simulacion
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


	void volverAlMenu(Pantalla*& pantalla);

	void dibujarCelda(const Ficha& zona, int valor, bool seleccionada, ALLEGRO_FONT* fuente) { //solo dibujos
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

public:
	PantallaJuegoAutomatico(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue) {
		calcularDisposicion(); //al iniciar hace los calculos de los tableros y lo necesario para generar un inicio aleatorio al momento
		restablecerMeta();
		generarInicioAleatorio();
	}

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override { //calcula todos los eventos para botones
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

	void dibujar(ALLEGRO_FONT* fuente) override { //dibujo principal de la pagina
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
			al_draw_text(fuente, al_map_rgb(60, 60, 60), centroPantalla, yTexto, ALLEGRO_ALIGN_CENTER,"Usa Anterior y Siguiente para ver la solución");
		else
			al_draw_text(fuente, al_map_rgb(60, 60, 60), centroPantalla, yTexto, ALLEGRO_ALIGN_CENTER,"Haz clic en dos fichas de un mismo tablero");
	}
};


/* Para las puntuaciones */
class PantallaPuntuaciones : public Pantalla {
private:
	vector<Registro> registros;
	boton botonMenu = { 600, 800, 850, 900, "	Menu" }; //solo existe un boton para este menu

	void volverAlMenu(Pantalla*& pantalla);

public:
	PantallaPuntuaciones(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue) {
		GestorPuntuaciones gestor; //se utilizan los metodos de la clase para el gestor de puntuaciones
		registros = gestor.ordenadas(); //se ordenan para mostrarse
	}

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override {
		if (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) return; //si es un eevento diferente a clic sale

		if (botonMenu.contiene(ev.mouse.x, ev.mouse.y)) //el unico boton si se toca regresa al menu
			volverAlMenu(pantalla);
	}

	void dibujar(ALLEGRO_FONT* fuente) override {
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
};


class PantallaAlias : public Pantalla { // pantalla para guardar la puntuacion obtenida antes
private:
	string alias;
	int puntos;
	boton botones[1] = { //es un vector por si se ocurria algo extra para meter
		{ 625, 520, 825, 600, "Guardar" }
	};

	// Guarda los puntos en el archivo y muestra las puntuaciones
	void guardarYMostrar(Pantalla*& pantalla) {
		if (alias.size() != 3) return;

		GestorPuntuaciones gestor;
		gestor.registrarPuntos(alias, puntos); //guarda el registro

		Pantalla* nueva = new PantallaPuntuaciones(display, event_queue); //se crea la nueva pantalla para dejarle el mando
		Pantalla* aux = pantalla;
		pantalla = nueva;
		delete aux; //se libera lo actual
	}

public:
	PantallaAlias(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, int puntos) : Pantalla(display, event_queue), puntos(puntos) {}

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override {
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

	void dibujar(ALLEGRO_FONT* fuente) override { //dibujo principal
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
};

class PantallaObjetivo : public Pantalla {
private:
	Ficha meta[3][3];
	bool porTiempo;
	float lado = 150;
	float origenX = 700;
	float origenY = 350;
	int selFila = -1;
	int selCol = -1;
	boton botones[3] = {
		{ 1300, 500, 1600, 600, "Jugar" },
		{ 1300, 650, 1600, 750, "Restablecer" },
		{ 1300, 800, 1600, 900, "Menu" }
	};

	void restablecer() { //igual al anterior
		for (int i = 0; i < 9; i++)
			meta[i / 3][i % 3].valor = (i + 1) % 9;
		selFila = -1;
		selCol = -1;
	}

	void volverAlMenu(Pantalla*& pantalla);

public:
	PantallaObjetivo(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue, bool porTiempo = false) : Pantalla(display, event_queue), porTiempo(porTiempo) {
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

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override {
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

	void dibujar(ALLEGRO_FONT* fuente) override { //dibujo de los recuadros y botones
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
};

//pantalla inicial de todo el programa, solo tiene botones para llamar a otras clases
class PantallaMenu : public Pantalla {
private:
	boton botones[4] = {
		{ 600, 250, 850, 350, "Jugar nivel 1" },
		{ 600, 400, 850, 500, "Jugar nivel 2" },
		{ 600, 550, 850, 650, "Jugar automático" },
		{ 600, 700, 850, 800, "Puntuaciones" }
	};
	ALLEGRO_FONT* fuenteTitulo = al_load_font("balatro.ttf", 90, 0);
public:
	PantallaMenu(ALLEGRO_DISPLAY* display, ALLEGRO_EVENT_QUEUE* event_queue) : Pantalla(display, event_queue) {}
	~PantallaMenu() {
		if (fuenteTitulo) al_destroy_font(fuenteTitulo); // libera la fuente del título
	}

	void evento(const ALLEGRO_EVENT& ev, Pantalla*& pantalla) override { //eventos para los botones del menu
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

	void dibujarTitulo() { //dibujo con sombras ufff
		al_draw_text(fuenteTitulo, al_map_rgb(40, 20, 0), 730, 75, ALLEGRO_ALIGN_CENTER, "8-PUZZLE");   // sombra
		al_draw_text(fuenteTitulo, al_map_rgb(102, 51, 0), 725, 70, ALLEGRO_ALIGN_CENTER, "8-PUZZLE");  // texto principal
	}

	void dibujar(ALLEGRO_FONT* fuente) override { //dibujo del menu de inicio
		dibujarTitulo();
		for (auto b : botones) { 
			al_draw_filled_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 102, 204));
			al_draw_text(fuente, al_map_rgb(255, 255, 255), (b.x1 + b.x2) / 2, (b.y1 + b.y2) / 2 - al_get_font_line_height(fuente) / 2,
				ALLEGRO_ALIGN_CENTER, b.texto.c_str());
			al_draw_rectangle(b.x1, b.y1, b.x2, b.y2, al_map_rgb(0, 0, 0), 4);
		}
	}
};

// FUNCIONES QUE DEPENDIAN DE OTRAS DECLARADAS DEBAJO DE SUS CLASES 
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

/* Las funciones que siguen son solo llamadas a menu, iguales pero de diferente clase */
void PantallaJuegoAutomatico::volverAlMenu(Pantalla*& pantalla) {  
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}

void PantallaPuntuaciones::volverAlMenu(Pantalla*& pantalla) {
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}

void PantallaObjetivo::volverAlMenu(Pantalla*& pantalla) {
	Pantalla* aux = pantalla;
	pantalla = new PantallaMenu(display, event_queue);
	delete aux;
}
/* ======================================================= */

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