#pragma once
#include <raylib.h>
#include <raymath.h>
#include <string>
#include "Estado.h"
#include "Boton.h"

class Configuracion
{
private:
	Vector2 mousePos;

	Rectangle barra;
	float valor;
	bool estaArrastrando = false;
	struct Circulo
	{
		float x;
		float y;
		float radio;
		Color color;
	};
	Circulo handle;
	Color colorBarra;
	Color colorFondo;

	float volumenActual;
	float tamanioLetra;
	std::string textoVolumen;

	std::string textoToggle;
	Rectangle botonToggle;
	Color colorBordeBoton;
	Color colorBotonSeleccionado;
	int anchoVentanaPrevio = 0;
	int altoVentanaPrevio = 0;
	bool tieneVentanaPrevia = false;

	Boton botonVolver;

public:
	Configuracion() = default;
	~Configuracion() = default;

	void Inicializar();
	void Draw();

	void Actualizar(Estado &estadoVolver);
};
