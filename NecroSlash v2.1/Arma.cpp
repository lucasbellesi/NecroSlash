#include "Arma.h"

Arma::Arma()
{
	danio = 1;
	cooldown = 1.0f;
	alcance = 128;
	cooldownTimer = 0.0f;

	frameRec = { 0, 0, 128, 128 };
}


void Arma::Actualizar(float tiempo) {
    if (cooldownTimer > 0) {
        cooldownTimer -= tiempo;
    }
}

bool Arma::puedeAtacar() {
    return cooldownTimer <= 0.0f;
}

void Arma::iniciarAtaque() {
    cooldownTimer = cooldown;
}

int Arma::getAlcance() {
	return alcance;
}

float Arma::getCooldownTimer() {
	return cooldownTimer;
}

int Arma::getDanio() {
	return danio;
}
