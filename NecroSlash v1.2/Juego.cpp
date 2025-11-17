#include "Juego.h"
#include <raylib.h>


void Juego::Actualizar()
{
	switch (estadoActual)
	{
	case Estado::MENU:
		menu.Actualizar(estadoActual);
		break;
	case Estado::JUGAR:
		partida.Actualizar(estadoActual);
		break;

	case Estado::CONFIGURACION:
		configuracion.volver(estadoActual);
		break;

	case Estado::INFO:
		info.Actualizar(estadoActual);
		break;

	case Estado::SALIR:
		exitFlag = true;
		break;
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