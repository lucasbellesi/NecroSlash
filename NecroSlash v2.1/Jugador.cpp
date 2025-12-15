#include "Jugador.h"
#include <cmath>

void Jugador::load(Texture2D sheetJug, Texture2D sheetArma)
{
	this->Espada = sheetArma;
	this->Carlos = sheetJug;

	vida = 5;
	puntos = 0;
	alias = "";
	velocidad = 240.0f; // pixeles por segundo
	movimiento = { 0,0 };

	tiempoInvencibleTimer = 0.0f;

	timerVisualAtaque = 0.0f;

	direccionAtaque = { 0,0 };

	hitbox = { 0, 0, 0, 0 };
	frameRecJug = { 128.0f, 128.0f, 128.0f, 128.0f };
	frameRecArma = { 0.0f, 0.0f, 128.f, 128.f };
	
	posicion = { 
		(GetScreenWidth() / 2.0f) - (frameRecJug.width / 2.0f),
		(GetScreenHeight() / 2.0f) - (frameRecJug.height / 2.0f)
	};
}

Arma& Jugador::getArma()
{
	return arma;
}

bool Jugador::EstaAtacando()
{
	return estaAtacando;
}

bool Jugador::ConsumirAtaqueRecienIniciado()
{
	if (ataqueRecienIniciado)
	{
		ataqueRecienIniciado = false;
		return true;
	}
	return false;
}

bool Jugador::PuedeRecibirDanio()
{
	return tiempoInvencibleTimer <= 0.0f;
}

bool Jugador::RecibirDanio(int danio)
{
	if (!PuedeRecibirDanio())
		return false;

	vida -= danio;
	tiempoInvencibleTimer = TIEMPO_INVENCIBLE;
	return true;
}

void Jugador::Actualizar()
{
	const float dt = GetFrameTime();
	float tolerancia = 0.40f;

	hitbox = {
		posicion.x + (frameRecJug.width * tolerancia / 2.0f) + 35.0f,
		posicion.y + (frameRecJug.height * tolerancia / 2.0f) + 40.0f,
		frameRecJug.width - (frameRecJug.width * tolerancia) - 55.0f,
		frameRecJug.height - (frameRecJug.height * tolerancia) - 55.0f
	};
	// Ampliar hitbox al doble manteniendo el centro
	const float centroX = hitbox.x + hitbox.width / 2.0f;
	const float centroY = hitbox.y + hitbox.height / 2.0f;
	hitbox.width *= 2.0f;
	hitbox.height *= 2.0f;
	hitbox.x = centroX - hitbox.width / 2.0f;
	hitbox.y = centroY - hitbox.height / 2.0f;
	Vector2 movimiento = { 0.0f, 0.0f };
	bool seEstaMoviendo = false;
	ataqueRecienIniciado = false;

	if (IsKeyDown(KEY_W)) movimiento.y = -1.0f;
	if (IsKeyDown(KEY_S)) movimiento.y = 1.0f;
	if (IsKeyDown(KEY_A)) movimiento.x = -1.0f;
	if (IsKeyDown(KEY_D)) movimiento.x = 1.0f;

	seEstaMoviendo = (movimiento.x != 0.0f || movimiento.y != 0.0f);

	if (seEstaMoviendo)
	{
		float longitud = sqrtf(movimiento.x * movimiento.x + movimiento.y * movimiento.y);
		if (longitud != 0) {
			movimiento.x /= longitud;
			movimiento.y /= longitud;
		}

		direccionAtaque = movimiento;

		posicion.x += movimiento.x * velocidad * dt;
		posicion.y += movimiento.y * velocidad * dt;
	}

	if (tiempoInvencibleTimer > 0.0f)
	{
		tiempoInvencibleTimer -= dt;
	}

	arma.Actualizar(dt);

	estaAtacando = false;

	const bool ctrlPresionado = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
	if (ataqueHabilitado && arma.puedeAtacar() && ctrlPresionado)
	{
		arma.iniciarAtaque();
		estaAtacando = true;
		ataqueRecienIniciado = true;

		timerVisualAtaque = 0.35f;
	}

	if (timerVisualAtaque > 0.0f)
	{
		timerVisualAtaque -= dt;
	}
	texturaMovimientoJug();
}


void Jugador::Draw()
{
	DrawTextureRec(Carlos, frameRecJug, posicion, WHITE);

	if (timerVisualAtaque > 0.0f)
	{
		Vector2 centroJugador = {
			posicion.x + (frameRecJug.width / 2.0f),
			posicion.y + (frameRecJug.height / 2.0f)
		};

		Vector2 posicionAtaque = {
			centroJugador.x + (direccionAtaque.x * 40.0f),
			centroJugador.y + (direccionAtaque.y * 40.0f)
		};

		Rectangle rectanguloAtaque = {
			posicionAtaque.x,
			posicionAtaque.y,
			frameRecArma.width,
			frameRecArma.height
		};

		Vector2 origen = {
			frameRecArma.width / 2.0f,
			frameRecArma.height / 2.0f
		};

		float angulo = atan2f(-direccionAtaque.y, -direccionAtaque.x) * RAD2DEG;

		DrawTexturePro(
			Espada,
			frameRecArma,
			rectanguloAtaque,
			origen,
			angulo,
			WHITE
		);
	}
}

void Jugador::texturaMovimientoJug()
{

	if (IsKeyDown(KEY_W))
	{
		frameRecJug.x = 128.0f;
		frameRecJug.y = 0.0f;
	}

	if (IsKeyDown(KEY_S))
	{
		frameRecJug.x = 128.0f;
		frameRecJug.y = 256.0f;
	}

	if (IsKeyDown(KEY_D))
	{
		frameRecJug.x = 256.0f;
		frameRecJug.y = 128.0f;
	}

	if (IsKeyDown(KEY_A))
	{
		frameRecJug.x = 0.0f;
		frameRecJug.y = 128.0f;
	}

	if (IsKeyDown(KEY_W) && IsKeyDown(KEY_D))
	{
		frameRecJug.x = 256.0f;
		frameRecJug.y = 0.0f;
	}
	if (IsKeyDown(KEY_W) && IsKeyDown(KEY_A))
	{
		frameRecJug.x = 0.0f;
		frameRecJug.y = 0.0f;
	}

	if (IsKeyDown(KEY_S) && IsKeyDown(KEY_D))
	{
		frameRecJug.x = 256.0f;
		frameRecJug.y = 256.0f;
	}

	if (IsKeyDown(KEY_S) && IsKeyDown(KEY_A))
	{
		frameRecJug.x = 0.0f;
		frameRecJug.y = 256.0f;
	}

	if (!IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_D))
	{
		frameRecJug.x = 128.0f;
		frameRecJug.y = 128.0f;
	}
}

int Jugador::getVida()
{
	return vida;
}

void Jugador::setPuntos(const int nuevosPuntos)
{
	puntos = nuevosPuntos; 
}

int Jugador::getPuntos()
{
	return puntos;
}

void Jugador::setAlias(std::string nuevoAlias)
{
	alias = nuevoAlias;
}

std::string Jugador::getAlias()
{
	return alias;
}

Vector2 Jugador::getDireccionAtaque()
{
	return direccionAtaque;
}

Rectangle Jugador::getFrameRecJug()
{
	return frameRecJug;
}

Rectangle Jugador::getHitbox()
{
	return hitbox;
}

void Jugador::setAtaqueHabilitado(bool habilitar)
{
	ataqueHabilitado = habilitar;
}
