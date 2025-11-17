#pragma once
#include "Boton.h"
#include "Estado.h"
#include <raylib.h>

class Menu
{
public:
	Menu() = default;
	~Menu();
	void Actualizar(Estado& estadoActual);
	void Draw();
	void Inicializar();

private:
	Boton botonJugar, botonConfig, botonInfo, botonSalir;

	std::string titulo = "NECROSLASH";
	Color colorTitulo{ 255, 232, 179, 255 };

	Vector2 tamanoLetra;
	Vector2 posicionTitulo;

	

	Texture2D Fondo;
};