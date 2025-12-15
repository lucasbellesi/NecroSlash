#include "Menu.h"
#include <raylib.h>

void Menu::Inicializar()
{
	Fondo = LoadTexture("Resources/Texturas/Fondos/menu_background.png");

	musicaMenu = LoadMusicStream("Resources/Audios/Fondos/Musica_menu.wav");
	musicaMenu.looping = true;
	PlayMusicStream(musicaMenu);

	tamanoLetra = MeasureTextEx(GetFontDefault(), titulo.c_str(), tamanoTitulo, espaciadoTitulo);
	posicionTitulo = {
		0,
		0
	};

	botonJugar.boton = { 0, 0, botonJugar.getAnchoBoton(), botonJugar.getAltoBoton() };
	botonJugar.texto = "JUGAR";

	botonConfig.boton = { 0, 0, botonConfig.getAnchoBoton(), botonConfig.getAltoBoton() };
	botonConfig.texto = "CONFIGURACION";

	botonInfo.boton = { 0, 0, botonInfo.getAnchoBoton(), botonInfo.getAltoBoton() };
	botonInfo.texto = "INFO";

	botonScore.boton = { 0, 0, botonScore.getAnchoBoton(), botonScore.getAltoBoton() };
	botonScore.texto = "SCOREBOARD";

	botonSalir.boton = { 0, 0, botonSalir.getAnchoBoton(), botonSalir.getAltoBoton() };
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

	posicionTitulo.x = (GetScreenWidth() * 0.5f) - (tamanoLetra.x * 0.5f);
	posicionTitulo.y = (GetScreenHeight() * 0.22f) - (tamanoLetra.y * 0.5f);

	// Título en "negrita": múltiples pasadas para engrosar
	const Vector2 offsets[] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
	for (const auto& off : offsets)
	{
		Vector2 pos = { posicionTitulo.x + off.x, posicionTitulo.y + off.y };
		DrawTextEx(GetFontDefault(), titulo.c_str(), pos, tamanoTitulo, espaciadoTitulo, colorTitulo);
	}
	DrawTextEx(GetFontDefault(), titulo.c_str(), posicionTitulo, tamanoTitulo, espaciadoTitulo, colorTitulo);

	botonJugar.boton.x = (GetScreenWidth() - botonJugar.getAnchoBoton()) / 2.0f;
	botonJugar.boton.y = (GetScreenHeight() / 2.0f) - (botonJugar.getAltoBoton() * 1.5f + botonJugar.getEspaciado() * 1.5f);

	botonConfig.boton.x = (GetScreenWidth() - botonConfig.getAnchoBoton()) / 2.0f;
	botonConfig.boton.y = (GetScreenHeight() / 2.0f) - (botonConfig.getAltoBoton() / 2 + botonConfig.getEspaciado() / 2);

	botonInfo.boton.x = (GetScreenWidth() - botonInfo.getAnchoBoton()) / 2.0f;
	botonInfo.boton.y = (GetScreenHeight() / 2.0f) + (botonInfo.getAltoBoton() / 2 + botonInfo.getEspaciado() / 2);

	botonScore.boton.x = (GetScreenWidth() - botonScore.getAnchoBoton()) / 2.0f;
	botonScore.boton.y = (GetScreenHeight() / 2.0f) + (botonScore.getAltoBoton() * 1.5f + botonScore.getEspaciado() * 1.5f);

	botonSalir.boton.x = (GetScreenWidth() - botonSalir.getAnchoBoton()) / 2.0f;
	botonSalir.boton.y = botonScore.boton.y + botonScore.getAltoBoton() + botonScore.getEspaciado();

	botonJugar.Draw();
	botonConfig.Draw();
	botonInfo.Draw();
	botonScore.Draw();
	botonSalir.Draw();
}

void Menu::Actualizar(Estado &estadoActual)
{
	if (botonJugar.fuePresionado()) estadoActual = Estado::REINICIAR;
	if (botonConfig.fuePresionado()) estadoActual = Estado::CONFIGURACION;
	if (botonInfo.fuePresionado()) estadoActual = Estado::INFO;
	if (botonScore.fuePresionado()) estadoActual = Estado::SCOREBOARD;
	if (botonSalir.fuePresionado()) estadoActual = Estado::SALIR;
}


Music& Menu::getMusicaMenu()
{
	return musicaMenu;
}

void Menu::PausarMusica()
{
	PauseMusicStream(musicaMenu);
}

void Menu::ReanudarMusica()
{
	ResumeMusicStream(musicaMenu);
}
