#include "Jugador.h"
#include <cmath>
#include <vector>

void Jugador::load(Texture2D sheetJug, Texture2D sheetArma)
{
	this->Espada = sheetArma;
	this->Carlos = sheetJug;

	vidaMaxima = 5;
	vida = vidaMaxima;
	puntos = 0;
	alias = "";
	velocidad = 240.0f; // pixeles por segundo
	movimiento = { 0,0 };

	tiempoInvencibleTimer = 0.0f;

	timerVisualAtaque = 0.0f;

	direccionAtaque = { 1.0f, 0.0f };
	ultimaDireccionAtaque = direccionAtaque;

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

void Jugador::Actualizar(const std::vector<Rectangle>& rocas)
{
	const float dt = GetFrameTime();
	float tolerancia = 0.40f;
	auto calcularHitbox = [&](const Vector2& pos) {
		Rectangle hb{
			pos.x + (frameRecJug.width * tolerancia / 2.0f) + 35.0f,
			pos.y + (frameRecJug.height * tolerancia / 2.0f) + 40.0f,
			frameRecJug.width - (frameRecJug.width * tolerancia) - 55.0f,
			frameRecJug.height - (frameRecJug.height * tolerancia) - 55.0f
		};
		const float centroX = hb.x + hb.width / 2.0f;
		const float centroY = hb.y + hb.height / 2.0f;
		hb.width *= 2.0f;
		hb.height *= 2.0f;
		hb.x = centroX - hb.width / 2.0f;
		hb.y = centroY - hb.height / 2.0f;
		return hb;
	};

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
		ultimaDireccionAtaque = direccionAtaque;

		Vector2 nuevaPos = {
			posicion.x + movimiento.x * velocidad * dt,
			posicion.y + movimiento.y * velocidad * dt
		};

		// Colisión con rocas: probar movimiento completo y por ejes
		Rectangle hbPropuesto = calcularHitbox(nuevaPos);
		auto colisiona = [&](const Rectangle& hb) {
			for (const auto& roca : rocas)
				if (CheckCollisionRecs(hb, roca)) return true;
			return false;
		};

		if (!colisiona(hbPropuesto))
		{
			posicion = nuevaPos;
		}
		else
		{
			// Probar eje X
			Vector2 posSoloX{ posicion.x + movimiento.x * velocidad * dt, posicion.y };
			if (!colisiona(calcularHitbox(posSoloX)))
				posicion.x = posSoloX.x;

			// Probar eje Y
			Vector2 posSoloY{ posicion.x, posicion.y + movimiento.y * velocidad * dt };
			if (!colisiona(calcularHitbox(posSoloY)))
				posicion.y = posSoloY.y;
		}
	}
	else
	{
		// Mantener la última dirección conocida para permitir ataques quieto sin dirección nula
		direccionAtaque = ultimaDireccionAtaque;
	}

	hitbox = calcularHitbox(posicion);

	if (tiempoInvencibleTimer > 0.0f)
	{
		tiempoInvencibleTimer -= dt;
	}

	arma.Actualizar(dt);

	estaAtacando = false;

	const bool ctrlPresionado = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
	Vector2 dirAtaque = seEstaMoviendo ? direccionAtaque : ultimaDireccionAtaque;
	const bool tieneDireccionValida = dirAtaque.x != 0.0f || dirAtaque.y != 0.0f;
	if (ataqueHabilitado && arma.puedeAtacar() && ctrlPresionado && tieneDireccionValida)
	{
		direccionAtaque = dirAtaque; // asegurar que el draw y el cálculo usen una dirección normalizada válida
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

void Jugador::Curar(int cantidad)
{
	vida += cantidad;
	if (vida > vidaMaxima) vida = vidaMaxima;
	if (vida < 0) vida = 0;
}
