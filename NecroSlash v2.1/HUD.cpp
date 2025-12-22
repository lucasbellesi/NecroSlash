#include "HUD.h"
#include <algorithm> // std::min
#include <string>

HUD::HUD(Jugador &jugadorRef)
	: jugador(jugadorRef)
{
	puntos = 0;
	vidaMaxima = jugador.getMaxVida();
	vidaActual = vidaMaxima > 0 ? static_cast<float>(jugador.getVida()) / static_cast<float>(vidaMaxima) : 0.0f;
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

	if (vidaActual < 0.0f)
		vidaActual = 0.0f;
	if (vidaActual > 1.0f)
		vidaActual = 1.0f;
}

void HUD::Draw()
{
	const Rectangle barraBase{20.0f, 20.0f, barraAncho, barraAlto};
	DrawRectangleRec(barraBase, GRAY);

	const float barraVidaAncho = (barraAncho - 2.0f * static_cast<float>(bordeAncho)) * vidaActual;
	const Rectangle barraVida{
		barraBase.x + static_cast<float>(bordeAncho),
		barraBase.y + static_cast<float>(bordeAncho),
		barraVidaAncho,
		barraAlto - 2.0f * static_cast<float>(bordeAncho)};
	DrawRectangleRec(barraVida, RED);

	DrawRectangleLinesEx(barraBase, static_cast<float>(bordeAncho), BLACK);

	std::string puntosTexto = "Puntos: " + std::to_string(jugador.getPuntos());
	DrawText(puntosTexto.c_str(), 20, 50, 20, WHITE);
}
