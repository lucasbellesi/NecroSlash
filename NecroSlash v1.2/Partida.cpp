#include "Partida.h"

Partida::Partida()
	: jugador(), hud(jugador)
{}

void Partida::Inicializar()
{
	fondo = LoadTexture("Resources/Texturas/Fondos/game_background.jpg");
	Carlos = LoadTexture("Resources/Texturas/Carlos/Carlos.png");
	Zombie = LoadTexture("Resources/Texturas/Zombie/Zombie.png");
	Espada = LoadTexture("Resources/Texturas/Armas/Ataque_faka.png");

	jugador.load(Carlos, Espada);

	camara.target = jugador.posicion;     // A dónde mira
	camara.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };  // Centro de pantalla
	camara.rotation = 0.0f;
	camara.zoom = 1.0f;
}


Partida::~Partida()
{
	UnloadTexture(fondo);
	UnloadTexture(Carlos);
	UnloadTexture(Zombie);
	UnloadTexture(Espada);
}


void Partida::SpawnearEnemigo()
{
	float x = GetRandomValue(0, GetScreenWidth() - 64);
	float y = GetRandomValue(0, GetScreenHeight() - 64);

	enemigos.push_back(Enemigo({ x, y }, Zombie));
}


void Partida::Actualizar(Estado &estadoVolver)
{
	Vector2 centroJugador = {
		jugador.posicion.x + (jugador.getFrameRecJug().width / 2.0f),
		jugador.posicion.y + (jugador.getFrameRecJug().height / 2.0f)
	};

	camara.target = centroJugador;

	jugador.Actualizar();
	hud.Actualizar();

	if (jugador.EstaAtacando())
	{
		Arma& arma = jugador.getArma();
		Vector2 dirAtaque = jugador.getDireccionAtaque();

		for (auto& enemigo : enemigos)
		{
			float distancia = Vector2Distance(jugador.posicion, enemigo.posicion);

			if (distancia <= arma.getAlcance() && distancia > 0)
			{
				Vector2 vectorAlEnemigo = { enemigo.posicion.x - jugador.posicion.x, enemigo.posicion.y - jugador.posicion.y };
				Vector2 vectorAlEnemigoNorm = Vector2Normalize(vectorAlEnemigo);
				float dot = Vector2DotProduct(vectorAlEnemigoNorm, dirAtaque);
				
				if (dot > 0.5f)
					enemigo.RecibirDanio(arma.getDanio());
			}
		}
	}

	static float tiempoSpawn = 2.0f;

	tiempoSpawn += GetFrameTime();

	if (tiempoSpawn > 2.0f && enemigos.size() < 10)
	{
		SpawnearEnemigo();
		tiempoSpawn = 0;
	}

	Rectangle hitboxJugador = jugador.getHitbox();

	for (auto& enemigo : enemigos)
	{
		enemigo.Actualizar(jugador.posicion);

		Rectangle hitboxEnemigo = enemigo.getHitbox();

		if (CheckCollisionRecs(hitboxJugador, hitboxEnemigo))
		{
			TraceLog(LOG_INFO, "!!! COLISION DETECTADA ENTRE JUGADOR Y ENEMIGO !!!");
			jugador.RecibirDanio(enemigo.getDanio());
		}
	}

	for (int i = enemigos.size() - 1; i >= 0; i--)
	{
		if (!enemigos[i].EstaVivo())
		{
			enemigos.erase(enemigos.begin() + i);
		}
	}

	if (jugador.getVida() <= 0)
	{
		estadoVolver = Estado::MENU;
	}
}

void Partida::Draw()
{
	Vector2 posicionFondo = {
			fmod(jugador.posicion.x, fondo.width),
			fmod(jugador.posicion.y, fondo.height)
	};

	for (int i = -2; i <= 2; i++) {
		for (int j = -2; j <= 2; j++) {
			DrawTexture(fondo,
				-posicionFondo.x + i * fondo.width,
				-posicionFondo.y + j * fondo.height,
				WHITE);
		}
	}

	BeginMode2D(camara);

	for (auto& enemigo : enemigos)
		enemigo.Draw();

	jugador.Draw();

	EndMode2D();

	hud.Draw();
}