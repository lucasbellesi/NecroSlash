#include "Partida.h"
#include <cmath>

Partida::Partida()
	: jugador(), hud(jugador)
{}

void Partida::Inicializar()
{
	// Descargar recursos anteriores si la partida ya fue inicializada antes
	if (recursosCargados)
		DescargarRecursos();

	fondo = LoadTexture("Resources/Texturas/Fondos/game_background.jpg");
	Carlos = LoadTexture("Resources/Texturas/Carlos/Carlos.png");
	Zombie = LoadTexture("Resources/Texturas/Zombie/Zombie.png");
	Espada = LoadTexture("Resources/Texturas/Armas/Ataque_faka.png");
	iconoArco = LoadTexture("Resources/Texturas/Armas/icono-arco.png");
	iconoMachete = LoadTexture("Resources/Texturas/Armas/icono-machete.png");
	flechaTex = LoadTexture("Resources/Texturas/Armas/daga-arrojadiza.png");
	rocaTex = LoadTexture("Resources/Texturas/Obstaculos/roca.png");

	zombieMuerto = LoadSound("Resources/Audios/Zombie/Zombie_Muerto.wav");
	sonidoEspada = LoadSound("Resources/Audios/Armas/Sonido_faka.wav");
	sonidoDanoJugador = LoadSound("Resources/Audios/Personajes/auch.wav");
	sonidoMuerteJugador = LoadSound("Resources/Audios/Personajes/aaaaih.wav");
	musicaFondo = LoadMusicStream("Resources/Audios/Fondos/ambience-loop.wav");
	musicaFondo.looping = true;
	PlayMusicStream(musicaFondo);
	recursosCargados = true;
	
	enemigos.clear();
	
	jugador.load(Carlos, Espada);

	camara.target = jugador.posicion;     // A dónde mira
	camara.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };  // Centro de pantalla
	camara.rotation = 0.0f;
	camara.zoom = 1.0f;

	puntosActual = 0;
	jugadorMurio = false;
	partidaTerminada = false;
	puntajeFinal = 0;

	oleadaActual = 0;
	enemigosPorOleada = 0;
	enemigosRestantesPorSpawnear = 0;
	tiempoEntreOleadas = 1.0f;
	timerEntreOleadas = 0.0f;
	esperandoSiguienteOleada = false;
	mensajeOleadaTimer = 0.0f;
	multiplicadorVelocidad = 1.0f;
	multiplicadorVida = 1.0f;
	velocidadBaseEnemigo = 60.0f;
	flechas.clear();
	flechasMaximas = 3;
	flechasDisponibles = flechasMaximas;
	velocidadFlecha = 600.0f;
	armaActual = ArmaSeleccionada::MACHETE;
	jugador.setAtaqueHabilitado(true);
	timerArco = 0.0f;
	enPausa = false;
	rocas.clear();
	GenerarRocas();

	IniciarNuevaOleada();
}


Partida::~Partida()
{
	DescargarRecursos();
}

void Partida::DescargarRecursos()
{
	if (!recursosCargados) return;

	StopMusicStream(musicaFondo);
	UnloadMusicStream(musicaFondo);

	UnloadSound(zombieMuerto);
	UnloadSound(sonidoEspada);
	UnloadSound(sonidoDanoJugador);
	UnloadSound(sonidoMuerteJugador);

	UnloadTexture(fondo);
	UnloadTexture(Carlos);
	UnloadTexture(Zombie);
	UnloadTexture(Espada);
	UnloadTexture(iconoArco);
	UnloadTexture(iconoMachete);
	UnloadTexture(flechaTex);
	UnloadTexture(rocaTex);

	recursosCargados = false;
}

void Partida::GenerarRocas()
{
	const int cantidad = 18;
	const float radioMin = 300.0f;
	const float radioMax = 1200.0f;
	const float tamX = static_cast<float>(rocaTex.width);
	const float tamY = static_cast<float>(rocaTex.height);
	rocas.reserve(cantidad);

	for (int i = 0; i < cantidad; ++i)
	{
		float angulo = DEG2RAD * static_cast<float>(GetRandomValue(0, 359));
		float radio = radioMin + static_cast<float>(GetRandomValue(0, static_cast<int>(radioMax - radioMin)));
		Vector2 pos{
			jugador.posicion.x + cosf(angulo) * radio,
			jugador.posicion.y + sinf(angulo) * radio
		};
		rocas.push_back(Rectangle{ pos.x, pos.y, tamX, tamY });
	}
}

bool Partida::ColisionaConRocas(const Rectangle& rect) const
{
	for (const auto& roca : rocas)
	{
		if (CheckCollisionRecs(rect, roca))
			return true;
	}
	return false;
}


void Partida::SpawnearEnemigo()
{
	// Spawn en un anillo alrededor del jugador, lejos de la vista
	const float radioMin = 450.0f;
	const float radioMax = 650.0f;
	for (int intento = 0; intento < 20; ++intento)
	{
		const float angulo = DEG2RAD * static_cast<float>(GetRandomValue(0, 359));
		const float radio = radioMin + static_cast<float>(GetRandomValue(0, static_cast<int>(radioMax - radioMin)));
		Vector2 spawnPos{
			jugador.posicion.x + cosf(angulo) * radio,
			jugador.posicion.y + sinf(angulo) * radio
		};
		Rectangle hb{
			spawnPos.x + 40.0f,
			spawnPos.y + 35.0f,
			128.0f - 83.0f,
			128.0f - 50.0f
		};
		if (!ColisionaConRocas(hb))
		{
			enemigos.push_back(Enemigo(spawnPos, Zombie));
			enemigos.back().setVelocidad(velocidadBaseEnemigo * multiplicadorVelocidad);
			const int saludEscalada = static_cast<int>(ceilf(saludBaseEnemigo * multiplicadorVida));
			enemigos.back().setSalud(saludEscalada);
			return;
		}
	}
}

void Partida::DispararFlecha(const Vector2& origen, const Vector2& direccion)
{
	if (flechasDisponibles <= 0) return;
	Vector2 dir = direccion;
	if (dir.x == 0.0f && dir.y == 0.0f) dir = { 1.0f, 0.0f };
	dir = Vector2Normalize(dir);
	float rot = atan2f(dir.y, dir.x) * RAD2DEG;
	flechas.push_back(Flecha{ origen, dir, true, rot, 0.0f });
	flechasDisponibles--;
}

void Partida::IniciarNuevaOleada()
{
	oleadaActual++;
	if (oleadaActual == 1)
	{
		multiplicadorVelocidad = 1.0f;
		multiplicadorVida = 1.0f;
	}
	else
	{
		multiplicadorVelocidad *= 1.1f;
		multiplicadorVida *= 1.2f;
	}

	if (oleadaActual == 1)
		enemigosRestantesPorSpawnear = 1;
	else
		enemigosRestantesPorSpawnear = 3 * (oleadaActual - 1);

	enemigosPorOleada = enemigosRestantesPorSpawnear;
	for (int i = 0; i < enemigosRestantesPorSpawnear; ++i)
		SpawnearEnemigo();

	enemigosRestantesPorSpawnear = 0;
	esperandoSiguienteOleada = false;
	mensajeOleadaTimer = 2.0f;
}


void Partida::Actualizar(Estado &estadoVolver)
{
	const float dt = GetFrameTime();

	if (IsKeyPressed(KEY_P))
		enPausa = !enPausa;

	UpdateMusicStream(musicaFondo);

	if (enPausa)
		return;

	Vector2 centroJugador = {
		jugador.posicion.x + (jugador.getFrameRecJug().width / 2.0f),
		jugador.posicion.y + (jugador.getFrameRecJug().height / 2.0f)
	};

	camara.target = centroJugador;

	jugador.Actualizar(rocas);
	if (jugador.ConsumirAtaqueRecienIniciado())
		PlaySound(sonidoEspada);
	hud.Actualizar();

	// Cambio de arma con Shift
	if (IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT))
	{
		if (armaActual == ArmaSeleccionada::MACHETE)
		{
			armaActual = ArmaSeleccionada::ARCO;
			jugador.setAtaqueHabilitado(false);
		}
		else
		{
			armaActual = ArmaSeleccionada::MACHETE;
			jugador.setAtaqueHabilitado(true);
		}
	}

	const bool ctrlPresionado = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
	if (timerArco > 0.0f) timerArco -= dt;

	if (armaActual == ArmaSeleccionada::ARCO && ctrlPresionado && timerArco <= 0.0f)
	{
		Vector2 dirDisparo = jugador.getDireccionAtaque();
		Vector2 centro = {
			jugador.posicion.x + (jugador.getFrameRecJug().width / 2.0f),
			jugador.posicion.y + (jugador.getFrameRecJug().height / 2.0f)
		};
		DispararFlecha(centro, dirDisparo);
		timerArco = cooldownArco;
	}

	for (auto& flecha : flechas)
	{
		if (!flecha.activa) continue;
		const float avance = velocidadFlecha * dt;
		flecha.posicion.x += flecha.direccion.x * avance;
		flecha.posicion.y += flecha.direccion.y * avance;
		flecha.distanciaRecorrida += avance;

		for (auto& enemigo : enemigos)
		{
			if (CheckCollisionPointRec(flecha.posicion, enemigo.getHitbox()))
			{
				enemigo.RecibirDanio(1000);
				flecha.activa = false;
				flecha.posicion = enemigo.posicion;
				break;
			}
		}

		const float maxRecorrido = flechaTex.width * 2.0f * 4.0f; // 4 sprites a escala 2x
		if (flecha.activa && flecha.distanciaRecorrida >= maxRecorrido)
		{
			flecha.activa = false;
		}
	}

	// Recoger flechas en el piso
	Rectangle hitboxJugador = jugador.getHitbox();
	for (size_t i = 0; i < flechas.size(); )
	{
		if (!flechas[i].activa && flechasDisponibles < flechasMaximas &&
			CheckCollisionPointRec(flechas[i].posicion, hitboxJugador))
		{
			flechasDisponibles++;
			flechas.erase(flechas.begin() + static_cast<long long>(i));
			continue;
		}
		++i;
	}

	if (mensajeOleadaTimer > 0.0f)
	{
		mensajeOleadaTimer -= dt;
		if (mensajeOleadaTimer < 0.0f) mensajeOleadaTimer = 0.0f;
	}

	if (esperandoSiguienteOleada)
	{
		timerEntreOleadas -= dt;
		if (timerEntreOleadas <= 0.0f)
		{
			IniciarNuevaOleada();
		}
	}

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

	for (auto& enemigo : enemigos)
	{
		enemigo.Actualizar(jugador.posicion, dt, rocas);

		Rectangle hitboxEnemigo = enemigo.getHitbox();

		if (CheckCollisionRecs(hitboxJugador, hitboxEnemigo))
		{
			if (jugador.RecibirDanio(enemigo.getDanio()))
			{
				PlaySound(sonidoDanoJugador);

				if (jugador.getVida() <= 0 && !jugadorMurio)
				{
					PlaySound(sonidoMuerteJugador);
					jugadorMurio = true;
				}
			}
		}
	}

	for (size_t i = enemigos.size(); i-- > 0; )
	{
		if (!enemigos[i].EstaVivo())
		{
			enemigos.erase(enemigos.begin() + static_cast<long long>(i));
			PlaySound(zombieMuerto);

			puntosActual = jugador.getPuntos();
			puntosActual++;
			jugador.setPuntos(puntosActual);
		}
	}

	if (enemigos.empty() && !esperandoSiguienteOleada)
	{
		esperandoSiguienteOleada = true;
		timerEntreOleadas = tiempoEntreOleadas;
	}

	if (jugador.getVida() <= 0)
	{
		StopMusicStream(musicaFondo);
		if (!partidaTerminada)
		{
			partidaTerminada = true;
			puntajeFinal = jugador.getPuntos();
			estadoVolver = Estado::SCOREBOARD;
		}
	}
}

void Partida::Draw()
{
	Vector2 posicionFondo = {
			fmodf(jugador.posicion.x, static_cast<float>(fondo.width)),
			fmodf(jugador.posicion.y, static_cast<float>(fondo.height))
	};

	for (int i = -2; i <= 2; i++) {
		for (int j = -2; j <= 2; j++) {
			const Vector2 posicionTile{
				-posicionFondo.x + static_cast<float>(i * fondo.width),
				-posicionFondo.y + static_cast<float>(j * fondo.height)
			};
			DrawTextureV(fondo, posicionTile, WHITE);
		}
	}

	BeginMode2D(camara);

	for (const auto& roca : rocas)
	{
		const Rectangle src{ 0,0,(float)rocaTex.width,(float)rocaTex.height };
		DrawTexturePro(
			rocaTex,
			src,
			Rectangle{ roca.x, roca.y, roca.width, roca.height },
			Vector2{ 0.0f, 0.0f },
			0.0f,
			WHITE
		);
	}

	for (auto& enemigo : enemigos)
		enemigo.Draw();

	for (auto& flecha : flechas)
	{
		Color color = flecha.activa ? WHITE : Color{ 200,200,200,200 };
		const Rectangle src{ 0,0,(float)flechaTex.width,(float)flechaTex.height };
		const float escala = 2.0f;
		const Rectangle dst{
			flecha.posicion.x,
			flecha.posicion.y,
			flechaTex.width * escala,
			flechaTex.height * escala
		};
		Vector2 origen{ dst.width / 2.0f, dst.height / 2.0f };
		DrawTexturePro(flechaTex, src, dst, origen, flecha.rotacion, color);
	}

	jugador.Draw();

	EndMode2D();

	if (mensajeOleadaTimer > 0.0f)
	{
		const int fontSize = 48;
		const char* mensaje = TextFormat("Oleada %d", oleadaActual);
		const int ancho = MeasureText(mensaje, fontSize);
		DrawText(mensaje,
			static_cast<int>((GetScreenWidth() - ancho) / 2.0f),
			static_cast<int>(GetScreenHeight() * 0.15f),
			fontSize,
			YELLOW);
	}

	hud.Draw();

	// Iconos de arma (esquina inferior izquierda)
	const float iconScale = 2.0f;
	const float iconSizeArco = iconoArco.width * iconScale;
	const float iconSizeMachete = iconoMachete.width * iconScale;
	const float margen = 16.0f;
	const float baseY = GetScreenHeight() - iconSizeArco - margen;

	const Rectangle srcArco{ 0,0,(float)iconoArco.width,(float)iconoArco.height };
	const Rectangle dstArco{ margen + iconSizeArco * 0.5f, baseY + iconSizeArco * 0.5f, iconSizeArco, iconSizeArco };
	const Rectangle srcMachete{ 0,0,(float)iconoMachete.width,(float)iconoMachete.height };
	const Rectangle dstMachete{ margen * 2.0f + iconSizeArco + iconSizeMachete * 0.5f, baseY + iconSizeMachete * 0.5f, iconSizeMachete, iconSizeMachete };

	Color colorArco = (armaActual == ArmaSeleccionada::ARCO) ? WHITE : Color{ 255,255,255,120 };
	Color colorMachete = (armaActual == ArmaSeleccionada::MACHETE) ? WHITE : Color{ 255,255,255,120 };

	DrawTexturePro(iconoArco, srcArco, dstArco, { iconSizeArco * 0.5f, iconSizeArco * 0.5f }, 0.0f, colorArco);
	DrawTexturePro(iconoMachete, srcMachete, dstMachete, { iconSizeMachete * 0.5f, iconSizeMachete * 0.5f }, 0.0f, colorMachete);

	// Contador de flechas disponibles (junto al icono del arco)
	const int fontSize = 24;
	std::string contador = "x" + std::to_string(flechasDisponibles);
	int anchoTexto = MeasureText(contador.c_str(), fontSize);
	DrawText(contador.c_str(),
		static_cast<int>(dstArco.x + dstArco.width * 0.5f + 12.0f),
		static_cast<int>(dstArco.y + dstArco.height * 0.5f - fontSize),
		fontSize,
		WHITE);

	if (enPausa)
	{
		const char* msg = "PAUSADO";
		const int fontSizePause = 48;
		const int ancho = MeasureText(msg, fontSizePause);
		DrawText(msg,
			(GetScreenWidth() - ancho) / 2,
			(int)(GetScreenHeight() * 0.45f),
			fontSizePause,
			YELLOW);
	}
}
