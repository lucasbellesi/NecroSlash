#include "Menu.h"
#include <raylib.h>

void Menu::Inicializar()
{
	// Cargar el fondo desde la carpeta de assets incluida en el proyecto
	Fondo = LoadTexture("assets/menu_background.png");

	tamanoLetra = MeasureTextEx(GetFontDefault(), titulo.c_str(), 54.0f, 2.0f);
	posicionTitulo = {
		(GetScreenWidth() * 0.5f) - (tamanoLetra.x * 0.5f),
		(GetScreenHeight() * 0.22f) - (tamanoLetra.y * 0.5f)
	};
	
	botonJugar.boton = { (GetScreenWidth() - botonJugar.getAnchoBoton()) / 2.0f, (GetScreenHeight() / 2.0f) - (botonJugar.getAltoBoton() * 1.5f + botonJugar.getEspaciado() * 1.5f), botonJugar.getAnchoBoton(), botonJugar.getAltoBoton() };
	botonJugar.texto = "JUGAR";

	botonConfig.boton = { (GetScreenWidth() - botonConfig.getAnchoBoton()) / 2.0f, (GetScreenHeight() / 2.0f) - (botonConfig.getAltoBoton() / 2 + botonConfig.getEspaciado() / 2), botonConfig.getAnchoBoton(), botonConfig.getAltoBoton() };
	botonConfig.texto = "CONFIGURACION";

	botonInfo.boton = { (GetScreenWidth() - botonInfo.getAnchoBoton()) / 2.0f, (GetScreenHeight() / 2.0f) + (botonInfo.getAltoBoton() / 2 + botonInfo.getEspaciado() / 2), botonInfo.getAnchoBoton(), botonInfo.getAltoBoton() };
	botonInfo.texto = "INFO";

	botonSalir.boton = { (GetScreenWidth() - botonSalir.getAnchoBoton()) / 2.0f, (GetScreenHeight() / 2.0f) + (botonSalir.getAltoBoton() * 1.5f + botonSalir.getEspaciado() * 1.5f), botonSalir.getAnchoBoton(), botonSalir.getAltoBoton() };
	botonSalir.texto = "SALIR";
}

Menu::~Menu()
{
	UnloadTexture(Fondo);
}

void Menu::Draw()
{
	DrawTexturePro(
		Fondo,
		Rectangle{ 0, 0, (float)Fondo.width, (float)Fondo.height },
		Rectangle{ 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() },
		Vector2{ 0, 0 },
		0.0f,
		WHITE
	);

	DrawTextEx(GetFontDefault(), titulo.c_str(), posicionTitulo, 54.0f, 2.0f, colorTitulo);

	botonJugar.Draw();
	botonConfig.Draw();
	botonInfo.Draw();
	botonSalir.Draw();
}

void Menu::Actualizar(Estado &estadoActual)
{
		if (botonJugar.fuePresionado()) estadoActual = Estado::JUGAR;
		if (botonConfig.fuePresionado()) estadoActual = Estado::CONFIGURACION;
		if (botonInfo.fuePresionado()) estadoActual = Estado::INFO;
		if (botonSalir.fuePresionado()) estadoActual = Estado::SALIR;
}
