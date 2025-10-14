#pragma once

#include <raylib.h>


class Screen;

class App{
public:
	App(int ancho, int altura);
	~App();

	void Run();

private:
	Texture2D Fondo;

	void toggleFullscreen();
};