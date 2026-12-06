#define _CRT_SECURE_NO_WARNINGS //para error por fopen

#include "GestorPuntuaciones.h"

#include <allegro5/allegro.h>
#include <algorithm>
#include <time.h>

using namespace std;

void GestorPuntuaciones::asignarFecha(Registro& r) const {
	time_t ahora = time(NULL);
	char texto[11];
	strftime(texto, sizeof(texto), "%d/%m/%Y", localtime(&ahora)); //guardamos la hora actual del sistema con localtime y los espacios / / / dentro de texto
	for (int i = 0; i < 11; i++)
		r.fecha[i] = texto[i]; //grabamos en el registro
}

vector<Registro> GestorPuntuaciones::cargar() const { // Guarda todos los registros en un vector de la estructura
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

bool GestorPuntuaciones::guardar(const vector<Registro>& lista) const { //se crea o inicia de 0 un archivo para escribir todos los registros incluyendo si se agregó uno nuevo
	ALLEGRO_FILE* archivo = al_fopen(nombreArchivo, "wb"); //se crea el archivo binario o se borra e inicia de cero
	if (!archivo) return false;

	for (const Registro& r : lista)  //por cada registro en el vector se guarda la estructura en el archivo
		al_fwrite(archivo, &r, sizeof(Registro));
	al_fclose(archivo);
	return true; //regresa true si fue exitoso
}

// Suma los puntos al jugador si ya existe o crea nuevo registro
bool GestorPuntuaciones::registrarPuntos(const string& alias, int puntos) const {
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
vector<Registro> GestorPuntuaciones::ordenadas() const {
	vector<Registro> lista = cargar();
	sort(lista.begin(), lista.end(), [](const Registro& a, const Registro& b) { //ordenamiento para verlo en descendente
		return a.puntos > b.puntos;
		});
	return lista;
}