#include "HUD.h"
#include <algorithm> // std::min
#include <string>

HUD::HUD(Jugador& jugadorRef)
	: jugador(jugadorRef)
{
	puntos = 0;
	vidaMaxima = 5;
	vidaActual = static_cast<float>(jugador.getVida()) / static_cast<float>(vidaMaxima);
	barraAncho = 200.0f;
	barraAlto = 20.0f;
	bordeAncho = 3;
}

void HUD::Actualizar()
{
	float vida = static_cast<float>(jugador.getVida());
	float objetivo;
	if (vidaMaxima > 0)
		objetivo = vida / static_cast<float>(vidaMaxima);
	else
		objetivo = 0.0f;

	const float suavizadoPorSeg = 6.0f;
	float dt = GetFrameTime();
	vidaActual += (objetivo - vidaActual) * std::min(1.0f, suavizadoPorSeg * dt);

	if (vidaActual < 0.0f) vidaActual = 0.0f;
	if (vidaActual > 1.0f) vidaActual = 1.0f;
}

void HUD::Draw()
{
	DrawRectangle(20, 20, barraAncho, barraAlto, GRAY);

	DrawRectangle(20 + bordeAncho, 20 + bordeAncho, (barraAncho - 2 * bordeAncho) * vidaActual, barraAlto - 2 * bordeAncho, RED);

	DrawRectangleLinesEx({ 20, 20, barraAncho, barraAlto }, bordeAncho, BLACK);

	std::string puntosTexto = "Puntos: " + std::to_string(jugador.getPuntos());
	DrawText(puntosTexto.c_str(), 20, 50, 20, WHITE);
}