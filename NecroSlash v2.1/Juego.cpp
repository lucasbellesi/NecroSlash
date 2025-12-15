#include "Juego.h"
#include <raylib.h>


void Juego::Actualizar()
{
	Estado estadoAnterior = estadoActual;
	const auto esEstadoMenu = [](Estado e) {
		return e == Estado::MENU || e == Estado::CONFIGURACION || e == Estado::INFO || e == Estado::SCOREBOARD;
	};

	switch (estadoActual)
	{
	case Estado::MENU:
		menu.Actualizar(estadoActual);
		break;
	case Estado::JUGAR:
		partida.Actualizar(estadoActual);
		break;

	case Estado::CONFIGURACION:
		configuracion.Actualizar(estadoActual);
		break;

	case Estado::INFO:
		info.Actualizar(estadoActual);
		break;

	case Estado::SCOREBOARD:
		scoreboard.Actualizar(estadoActual);
		break;

	case Estado::SALIR:
		exitFlag = true;
		break;

	case Estado::REINICIAR:
		partida.Inicializar();
		estadoActual = Estado::JUGAR;
		break;

	}

	const bool estabaEnMenu = esEstadoMenu(estadoAnterior);
	const bool estaEnMenu = esEstadoMenu(estadoActual);

	if (estabaEnMenu && !estaEnMenu)
		menu.PausarMusica();
	else if (!estabaEnMenu && estaEnMenu)
		menu.ReanudarMusica();

	if (estaEnMenu)
	{
		UpdateMusicStream(menu.getMusicaMenu());
		noMenu = true;
	}

	if (estadoAnterior != Estado::SCOREBOARD && estadoActual == Estado::SCOREBOARD)
	{
		if (partida.EstaTerminada())
			scoreboard.SetNuevoScore(partida.getPuntajeFinal());
		else
			scoreboard.SetSinScore();
	}
}

void Juego::Draw()
{
	BeginDrawing();

	ClearBackground(BLACK);

	switch (estadoActual)
	{
		case Estado::MENU:
			menu.Draw();
			break;

		case Estado::JUGAR:
			partida.Draw();
			break;

		case Estado::CONFIGURACION:
			configuracion.Draw();
			break;

		case Estado::INFO:
			info.Draw();
			break;

		case Estado::SCOREBOARD:
			scoreboard.Draw();
			break;
	}
	EndDrawing();
}

void Juego::Run()
{
	while (!WindowShouldClose() && !exitFlag)
	{
		Actualizar();
		Draw();
	}
}

void Juego::Shutdown()
{
	if (shutdownDone) return;
	shutdownDone = true;

	// Liberar recursos que dependen del dispositivo de audio antes de cerrarlo
	partida.DescargarRecursos();
	menu.DescargarRecursos();
	if (IsAudioDeviceReady())
	{
		StopMusicStream(menu.getMusicaMenu());
		UnloadMusicStream(menu.getMusicaMenu());
	}

	if (IsAudioDeviceReady())
		CloseAudioDevice();
	if (IsWindowReady())
		CloseWindow();
}
