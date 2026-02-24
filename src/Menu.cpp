#include "Menu.h"
#include <raylib.h>

void Menu::Inicializar()
{
	botonJugar.boton = {0, 0, botonJugar.getAnchoBoton(), botonJugar.getAltoBoton()};
	botonJugar.texto = "JUGAR";

	botonConfig.boton = {0, 0, botonConfig.getAnchoBoton(), botonConfig.getAltoBoton()};
	botonConfig.texto = "CONFIGURACION";

	botonInfo.boton = {0, 0, botonInfo.getAnchoBoton(), botonInfo.getAltoBoton()};
	botonInfo.texto = "INFO";

	botonScore.boton = {0, 0, botonScore.getAnchoBoton(), botonScore.getAltoBoton()};
	botonScore.texto = "SCOREBOARD";

	botonSalir.boton = {0, 0, botonSalir.getAnchoBoton(), botonSalir.getAltoBoton()};
	botonSalir.texto = "SALIR";

	Fondo = LoadTexture("Resources/Texturas/Fondos/menu_background.png");
	fondoCargado = Fondo.id != 0;

	musicaMenu = LoadMusicStream("Resources/Audios/Fondos/Musica_menu.wav");
	if (!musicaMenu.ctxData)
		TraceLog(LOG_ERROR, "No se pudo cargar la musica de menu");
	else
	{
		musicaMenu.looping = true;
		PlayMusicStream(musicaMenu);
	}

	const float tamFuenteTitulo = 65.0f; // 20% más grande que 54
	tamanoLetra = MeasureTextEx(GetFontDefault(), titulo.c_str(), tamFuenteTitulo, 2.0f);
	posicionTitulo = {
		0,
		0};

}

Menu::~Menu()
{
	DescargarRecursos();
}

void Menu::DescargarRecursos()
{
	if (fondoCargado && Fondo.id != 0)
	{
		UnloadTexture(Fondo);
		Fondo = Texture2D{};
		fondoCargado = false;
	}
	if (musicaMenu.ctxData)
	{
		StopMusicStream(musicaMenu);
		UnloadMusicStream(musicaMenu);
		musicaMenu = Music{};
	}
}

void Menu::Draw()
{
	if (fondoCargado && Fondo.id != 0)
	{
		DrawTexturePro(
			Fondo,
			Rectangle{0, 0, (float)Fondo.width, (float)Fondo.height},
			Rectangle{0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
			Vector2{0, 0},
			0.0f,
			WHITE);
	}

	posicionTitulo.x = (GetScreenWidth() * 0.5f) - (tamanoLetra.x * 0.5f);
	posicionTitulo.y = (GetScreenHeight() * 0.22f) - (tamanoLetra.y * 0.5f);

	const float tamFuenteTitulo = 65.0f;
	DrawTextEx(GetFontDefault(), titulo.c_str(), posicionTitulo, tamFuenteTitulo, 2.0f, colorTitulo);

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
	if (botonJugar.fuePresionado())
		estadoActual = Estado::REINICIAR;
	if (botonConfig.fuePresionado())
		estadoActual = Estado::CONFIGURACION;
	if (botonInfo.fuePresionado())
		estadoActual = Estado::INFO;
	if (botonScore.fuePresionado())
		estadoActual = Estado::SCOREBOARD;
	if (botonSalir.fuePresionado())
		estadoActual = Estado::SALIR;
}

Music &Menu::getMusicaMenu()
{
	return musicaMenu;
}

bool Menu::MusicaDisponible() const
{
	return musicaMenu.ctxData != nullptr;
}

void Menu::PausarMusica()
{
	if (musicaMenu.ctxData)
		PauseMusicStream(musicaMenu);
}

void Menu::ReanudarMusica()
{
	if (musicaMenu.ctxData)
		ResumeMusicStream(musicaMenu);
}
