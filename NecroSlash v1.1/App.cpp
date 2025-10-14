#include "App.h"
#include "Boton.h"
#include <raylib.h>

Boton Boton;

App::App(int ancho, int altura)
{
	InitWindow(ancho, altura, "NecroSlash");
	SetTargetFPS(60);
}

App::~App()
{
	UnloadTexture(App::Fondo);
	CloseWindow();
}

void App::Run()
{
	while (!WindowShouldClose())
	{
		App::Fondo = LoadTexture("Source/menu_background.png");
		BeginDrawing();

		DrawTexturePro(
			Fondo,
			Rectangle{ 0, 0, (float)Fondo.width, (float)Fondo.height },
			Rectangle{ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() },
			Vector2{ 0, 0 },
			0.0f,
			WHITE
		);
		toggleFullscreen();
		
		Boton.Draw();

		EndDrawing();
	}
}




void App::toggleFullscreen()
{
	if (IsKeyPressed(KEY_F11))
		{
			int monitor = GetCurrentMonitor();
			int monitorWidth = GetMonitorWidth(monitor);
			int monitorHeight = GetMonitorHeight(monitor);

			if (!IsWindowFullscreen())
			{
				SetWindowState(FLAG_WINDOW_UNDECORATED);
				SetWindowSize(monitorWidth, monitorHeight);
				SetWindowMonitor(monitor);
				ToggleFullscreen();
			}
			else
			{
				ClearWindowState(FLAG_WINDOW_UNDECORATED);
				ToggleFullscreen();
				SetWindowSize(1280, 720);
				SetWindowPosition((monitorWidth - 1280) / 2, (monitorHeight - 720) / 2);
			}
		}
}