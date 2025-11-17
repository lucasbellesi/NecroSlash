#pragma once
#include "Menu.h"
#include "Partida.h"
#include "Configuracion.h"
#include "Informacion.h"
#include <raylib.h>


class Screen;

class Juego{
public:
	Juego(int ancho, int altura)
	{
		InitWindow(ancho, altura, "NecroSlash");
		ChangeDirectory(GetApplicationDirectory());
		SetTargetFPS(60);
		SetExitKey(KEY_F1);
		ToggleFullscreen();
		menu.Inicializar();
		configuracion.Inicializar();
		partida.Inicializar();
		info.Inicializar();
	}
	~Juego() = default;

	void Draw();
	void Actualizar();

	void Run();

private:
	bool exitFlag = false;

	Estado estadoActual = Estado::JUGAR;

	Menu menu;
	Partida partida;
	Configuracion configuracion;
	Informacion info;
};