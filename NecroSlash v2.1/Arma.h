#pragma once
#include <raylib.h>


class Arma
{
private:
	int danio;
	float cooldown;
	float cooldownTimer;
	int alcance;

	Rectangle frameRec;

public:
	Arma();
	~Arma() = default;

	void Actualizar(float);

	int getAlcance();
	float getCooldownTimer();
	int getDanio();

	bool puedeAtacar();
	void iniciarAtaque();
};
