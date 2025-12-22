#pragma once
#include <raylib.h>
#include "Jugador.h"

class HUD
{
private:
	int puntos;
	float vidaActual;
	int vidaMaxima;
	float barraAncho;
	float barraAlto;
	int bordeAncho;

	Jugador &jugador;

public:
	HUD(Jugador &jugadorRef);
	~HUD() = default;

	void Actualizar();
	void Draw();
};