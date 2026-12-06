#pragma once

#include <string>
#include <vector>

struct Registro { // Para las puntuaciones
	char alias[4];   // 3 caracteres + '\0'
	char fecha[11];  // dd/mm/aaaa + '\0'
	int puntos;
};

class GestorPuntuaciones {
private:
	const char* nombreArchivo = "puntuaciones.dat";
	void asignarFecha(Registro& r) const;

public:
	std::vector<Registro> cargar() const; // Guarda todos los registros en un vector de la estructura
	bool guardar(const std::vector<Registro>& lista) const; //se crea o inicia de 0 un archivo para escribir todos los registros incluyendo si se agregó uno nuevo
	bool registrarPuntos(const std::string& alias, int puntos) const; // Suma los puntos al jugador si ya existe o crea nuevo registro
	std::vector<Registro> ordenadas() const; // Ordenamos para verlo mejor
};