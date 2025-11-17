#include "Jugador.h"

void Jugador::load(Texture2D sheetJug, Texture2D sheetArma)
{
	this->Espada = sheetArma;
	this->Carlos = sheetJug;

	vida = 5;
	puntos = 0;
	alias = "";
	velocidad = 4.0f;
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

bool Jugador::PuedeRecibirDanio()
{
	return tiempoInvencibleTimer <= 0.0f;
}

void Jugador::RecibirDanio(int danio)
{
	if (PuedeRecibirDanio())
	{
		vida -= danio;
		tiempoInvencibleTimer = TIEMPO_INVENCIBLE;
		TraceLog(LOG_INFO, "¡Jugador golpeado! Vida restante: %d | Timer invencible reiniciado a %.2f", vida, tiempoInvencibleTimer);
	}
	else
	TraceLog(LOG_INFO, "Jugador es invencible (%.2f segundos restantes)", tiempoInvencibleTimer);
}

void Jugador::Actualizar()
{
	float tolerancia = 0.40f;

	hitbox = {
		posicion.x + (frameRecJug.width * tolerancia / 2.0f) + 14.0f,
		posicion.y + (frameRecJug.height * tolerancia / 2.0f) + 15.0f,
		frameRecJug.width - (frameRecJug.width * tolerancia) - 22.0f,
		frameRecJug.height - (frameRecJug.height * tolerancia) - 5.0f
	};
	Vector2 movimiento = { 0.0f, 0.0f };
	bool seEstaMoviendo = false;

	if (IsKeyDown(KEY_W)) movimiento.y = -1.0f;
	if (IsKeyDown(KEY_S)) movimiento.y = 1.0f;
	if (IsKeyDown(KEY_A)) movimiento.x = -1.0f;
	if (IsKeyDown(KEY_D)) movimiento.x = 1.0f;

	seEstaMoviendo = (movimiento.x != 0.0f || movimiento.y != 0.0f);

	if (seEstaMoviendo)
	{
		float longitud = sqrt(movimiento.x * movimiento.x + movimiento.y * movimiento.y);
		if (longitud != 0) {
			movimiento.x /= longitud;
			movimiento.y /= longitud;
		}

		direccionAtaque = movimiento;

		posicion.x += movimiento.x * velocidad;
		posicion.y += movimiento.y * velocidad;
	}

	if (tiempoInvencibleTimer > 0.0f)
	{
		tiempoInvencibleTimer -= GetFrameTime();
		TraceLog(LOG_INFO, "Timer invencible: %.2f", tiempoInvencibleTimer);
	}

	arma.Actualizar(GetFrameTime());

	estaAtacando = false;

	if (arma.puedeAtacar())
	{
		arma.iniciarAtaque();
		estaAtacando = true;

		timerVisualAtaque = 0.35f;
	}

	if (timerVisualAtaque > 0.0f)
	{
		timerVisualAtaque -= GetFrameTime();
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

		float angulo = atan2(-direccionAtaque.y, -direccionAtaque.x) * RAD2DEG;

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

void Jugador::setPuntos(const int* nuevosPuntos)
{
	puntos = *nuevosPuntos; 
}

int Jugador::getPuntos()
{
	return puntos;
}

void Jugador::setAlias(const std::string* nuevoAlias)
{
	alias = *nuevoAlias;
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