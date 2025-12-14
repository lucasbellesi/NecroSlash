#pragma once
#include "Menu.h"
#include "Partida.h"
#include "Configuracion.h"
#include "Informacion.h"
#include "Scoreboard.h"
#include <raylib.h>


class Juego{
public:
	Juego(int ancho, int altura)
	{
		InitWindow(ancho, altura, "NecroSlash");
		InitAudioDevice();
		SetMasterVolume(0.5f);
		ChangeDirectory(GetApplicationDirectory());
		SetTargetFPS(60);
		SetExitKey(KEY_F1);
		menu.Inicializar();
		configuracion.Inicializar();
		partida.Inicializar();
		info.Inicializar();
		scoreboard.Inicializar();
	}
	~Juego()
	{
		UnloadMusicStream(menu.getMusicaMenu());
		CloseAudioDevice();
		CloseWindow();
	}

	void Draw();
	void Actualizar();

	void Run();

private:
	bool exitFlag = false;
	bool noMenu = false;

	Estado estadoActual = Estado::MENU;

	Menu menu;
	Partida partida;
	Configuracion configuracion;
	Informacion info;
	Scoreboard scoreboard;
};
