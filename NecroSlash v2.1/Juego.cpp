#include "Juego.h"
#include <raylib.h>


void Juego::Actualizar()
{
	Estado estadoAnterior = estadoActual;
	if (estadoActual == Estado::MENU || estadoActual == Estado::CONFIGURACION || estadoActual == Estado::INFO || estadoActual == Estado::SCOREBOARD)
	{
		UpdateMusicStream(menu.getMusicaMenu());
		noMenu = true;
	}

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
