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

	Music& getMusicaMenu();
	void PausarMusica();
	void ReanudarMusica();

private:
	Boton botonJugar, botonConfig, botonInfo, botonSalir;
	Boton botonScore;

	std::string titulo = "NECROSLASH";
	Color colorTitulo{ 255, 232, 179, 255 };
	float tamanoTitulo = 65.0f; // 20% mayor que antes
	float espaciadoTitulo = 2.0f;

	Vector2 tamanoLetra;
	Vector2 posicionTitulo;

	Music musicaMenu;

	Texture2D Fondo;
};
