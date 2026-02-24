#include "Partida.h"
#include <cmath>
#include <algorithm>

Partida::Partida()
	: jugador(), hud(jugador)
{
}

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
	cercaTex = LoadTexture("Resources/Texturas/Obstaculos/cerca-alambrada.png");
	cercaVertTex = LoadTexture("Resources/Texturas/Obstaculos/cerca-alambrada-vertical.png");
	mateTex = LoadTexture("Resources/Texturas/Objetos/mate.png");
	empanadaTex = LoadTexture("Resources/Texturas/Objetos/empanada.png");

	zombieMuerto = LoadSound("Resources/Audios/Zombie/Zombie_Muerto.wav");
	sonidoEspada = LoadSound("Resources/Audios/Armas/Sonido_faka.wav");
	sonidoDanoJugador = LoadSound("Resources/Audios/Personajes/auch.wav");
	sonidoMuerteJugador = LoadSound("Resources/Audios/Personajes/aaaaih.wav");
	sonidoMate = LoadSound("Resources/Audios/Objetos/sonido-mate.wav");
	sonidoEmpanada = LoadSound("Resources/Audios/Objetos/sonido-comer.wav");
	musicaFondo = LoadMusicStream("Resources/Audios/Fondos/ambience-loop.wav");
	musicaFondo.looping = true;

	const bool texturasOk =
		fondo.id != 0 && Carlos.id != 0 && Zombie.id != 0 &&
		Espada.id != 0 && iconoArco.id != 0 && iconoMachete.id != 0 &&
		flechaTex.id != 0 && rocaTex.id != 0 && cercaTex.id != 0 && cercaVertTex.id != 0 && mateTex.id != 0 && empanadaTex.id != 0;
	const bool sonidosOk =
		zombieMuerto.frameCount > 0 && sonidoEspada.frameCount > 0 &&
		sonidoDanoJugador.frameCount > 0 && sonidoMuerteJugador.frameCount > 0 &&
		sonidoMate.frameCount > 0 && sonidoEmpanada.frameCount > 0;
	const bool musicaOk = musicaFondo.ctxData != nullptr;

	if (!texturasOk || !sonidosOk || !musicaOk)
	{
		TraceLog(LOG_ERROR, "Fallo al cargar recursos de Partida: texturasOk=%s sonidosOk=%s musicaOk=%s",
				 texturasOk ? "true" : "false",
				 sonidosOk ? "true" : "false",
				 musicaOk ? "true" : "false");
		DescargarRecursos();
		return;
	}

	PlayMusicStream(musicaFondo);
	recursosCargados = true;

	enemigos.clear();
	empanadas.clear();

	jugador.load(Carlos, Espada);
	velocidadJugadorBase = jugador.getVelocidad();

	camara.target = jugador.posicion;									 // A dónde mira
	camara.offset = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f}; // Centro de pantalla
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
	GenerarCercas();
	RefrescarColisionObstaculos();
	mateDisponible = false;
	mateActivo = false;
	mateTimer = 0.0f;

	IniciarNuevaOleada();
}

Partida::~Partida()
{
	DescargarRecursos();
}

void Partida::DescargarRecursos()
{
	if (!recursosCargados)
		return;

	if (IsAudioDeviceReady())
	{
		if (musicaFondo.ctxData)
		{
			StopMusicStream(musicaFondo);
			UnloadMusicStream(musicaFondo);
		}
		if (zombieMuerto.frameCount > 0)
			UnloadSound(zombieMuerto);
		if (sonidoEspada.frameCount > 0)
			UnloadSound(sonidoEspada);
		if (sonidoDanoJugador.frameCount > 0)
			UnloadSound(sonidoDanoJugador);
		if (sonidoMuerteJugador.frameCount > 0)
			UnloadSound(sonidoMuerteJugador);
		if (sonidoMate.frameCount > 0)
			UnloadSound(sonidoMate);
		if (sonidoEmpanada.frameCount > 0)
			UnloadSound(sonidoEmpanada);
	}

	if (fondo.id)
		UnloadTexture(fondo);
	if (Carlos.id)
		UnloadTexture(Carlos);
	if (Zombie.id)
		UnloadTexture(Zombie);
	if (Espada.id)
		UnloadTexture(Espada);
	if (iconoArco.id)
		UnloadTexture(iconoArco);
	if (iconoMachete.id)
		UnloadTexture(iconoMachete);
	if (flechaTex.id)
		UnloadTexture(flechaTex);
	if (rocaTex.id)
		UnloadTexture(rocaTex);
	if (cercaTex.id)
		UnloadTexture(cercaTex);
	if (cercaVertTex.id)
		UnloadTexture(cercaVertTex);
	if (mateTex.id)
		UnloadTexture(mateTex);
	if (empanadaTex.id)
		UnloadTexture(empanadaTex);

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
			jugador.posicion.y + sinf(angulo) * radio};
		rocas.push_back(Rectangle{pos.x, pos.y, tamX, tamY});
	}
}

void Partida::GenerarCercas()
{
	tamCercaHorX = static_cast<float>(cercaTex.width);
	tamCercaHorY = static_cast<float>(cercaTex.height);
	tamCercaVertX = static_cast<float>(cercaVertTex.width);
	tamCercaVertY = static_cast<float>(cercaVertTex.height);
	const int tiles = 40;
	const float totalAncho = tamCercaHorX * tiles;
	const float totalAlto = tamCercaVertY * tiles;
	const Rectangle recJug = jugador.getFrameRecJug();
	const float centroX = jugador.posicion.x + recJug.width / 2.0f;
	const float centroY = jugador.posicion.y + recJug.height / 2.0f;
	mapaMinX = centroX - totalAncho / 2.0f;
	mapaMaxX = centroX + totalAncho / 2.0f;
	mapaMinY = centroY - totalAlto / 2.0f;
	mapaMaxY = centroY + totalAlto / 2.0f;

	cercasHoriz.clear();
	cercasVert.clear();
	for (int i = 0; i < tiles; ++i)
	{
		// Superior
		cercasHoriz.push_back(Rectangle{mapaMinX + i * tamCercaHorX, mapaMinY, tamCercaHorX, tamCercaHorY});
		// Inferior
		cercasHoriz.push_back(Rectangle{mapaMinX + i * tamCercaHorX, mapaMaxY - tamCercaHorY, tamCercaHorX, tamCercaHorY});
		// Izquierda
		cercasVert.push_back(Rectangle{mapaMinX, mapaMinY + i * tamCercaVertY, tamCercaVertX, tamCercaVertY});
		// Derecha
		cercasVert.push_back(Rectangle{mapaMaxX - tamCercaVertX, mapaMinY + i * tamCercaVertY, tamCercaVertX, tamCercaVertY});
	}
}

void Partida::RefrescarColisionObstaculos()
{
	colisionObstaculos.clear();
	colisionObstaculos.reserve(rocas.size() + cercasHoriz.size() + cercasVert.size());
	colisionObstaculos.insert(colisionObstaculos.end(), rocas.begin(), rocas.end());
	colisionObstaculos.insert(colisionObstaculos.end(), cercasHoriz.begin(), cercasHoriz.end());
	colisionObstaculos.insert(colisionObstaculos.end(), cercasVert.begin(), cercasVert.end());
}

void Partida::SpawnearMate()
{
	if (mateDisponible || mateActivo)
		return;
	const float posX = (mapaMinX + mapaMaxX) * 0.5f - mateTex.width * 0.5f;
	const float posY = (mapaMinY + mapaMaxY) * 0.5f - mateTex.height * 0.5f;
	mateRect = {posX, posY, static_cast<float>(mateTex.width), static_cast<float>(mateTex.height)};
	mateDisponible = true;
}

void Partida::AplicarMate()
{
	mateDisponible = false;
	mateActivo = true;
	mateTimer = config.mateDuracionSeg;
	jugador.setVelocidad(velocidadJugadorBase * config.mateVelocidadMultiplicador);
	if (IsAudioDeviceReady() && sonidoMate.frameCount > 0)
		PlaySound(sonidoMate);
}

void Partida::ActualizarBuffMate(float dt)
{
	if (!mateActivo)
		return;
	mateTimer -= dt;
	if (mateTimer <= 0.0f)
	{
		mateTimer = 0.0f;
		mateActivo = false;
		jugador.setVelocidad(velocidadJugadorBase);
	}
}

bool Partida::ColisionaConObstaculos(const Rectangle &rect) const
{
	for (const auto &roca : colisionObstaculos)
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
	const int intentosMaximos = 60;
	Vector2 spawnPos{};
	bool colocado = false;

	for (int intento = 0; intento < intentosMaximos; ++intento)
	{
		const float angulo = DEG2RAD * static_cast<float>(GetRandomValue(0, 359));
		const float radio = radioMin + static_cast<float>(GetRandomValue(0, static_cast<int>(radioMax - radioMin)));
		spawnPos = {
			jugador.posicion.x + cosf(angulo) * radio,
			jugador.posicion.y + sinf(angulo) * radio};
		// Evitar spawn fuera de los limites; se recorta a un margen dentro de la cerca
		const float margenX = std::max(tamCercaHorX, tamCercaVertX);
		const float margenY = std::max(tamCercaHorY, tamCercaVertY);
		spawnPos.x = std::max(mapaMinX + margenX, std::min(spawnPos.x, mapaMaxX - margenX * 2.0f));
		spawnPos.y = std::max(mapaMinY + margenY, std::min(spawnPos.y, mapaMaxY - margenY * 2.0f));
		Rectangle hb{
			spawnPos.x + 40.0f,
			spawnPos.y + 35.0f,
			128.0f - 83.0f,
			128.0f - 50.0f};

		if (!ColisionaConObstaculos(hb))
		{
			colocado = true;
			break;
		}
	}

	if (!colocado)
	{
		// Fallback: alejar el spawn para garantizar la cantidad de enemigos
		const float angulo = DEG2RAD * static_cast<float>(GetRandomValue(0, 359));
		const float radio = radioMax + 400.0f;
		spawnPos = {
			jugador.posicion.x + cosf(angulo) * radio,
			jugador.posicion.y + sinf(angulo) * radio};
		const float margenX = std::max(tamCercaHorX, tamCercaVertX);
		const float margenY = std::max(tamCercaHorY, tamCercaVertY);
		spawnPos.x = std::max(mapaMinX + margenX, std::min(spawnPos.x, mapaMaxX - margenX * 2.0f));
		spawnPos.y = std::max(mapaMinY + margenY, std::min(spawnPos.y, mapaMaxY - margenY * 2.0f));
	}

	enemigos.push_back(Enemigo(spawnPos, Zombie));
	enemigos.back().setVelocidad(velocidadBaseEnemigo * multiplicadorVelocidad);
	const int saludEscalada = static_cast<int>(ceilf(saludBaseEnemigo * multiplicadorVida));
	enemigos.back().setSalud(saludEscalada);
}

void Partida::DispararFlecha(const Vector2 &origen, const Vector2 &direccion)
{
	if (flechasDisponibles <= 0)
		return;
	Vector2 dir = direccion;
	if (dir.x == 0.0f && dir.y == 0.0f)
		dir = {1.0f, 0.0f};
	dir = Vector2Normalize(dir);
	float rot = atan2f(dir.y, dir.x) * RAD2DEG;
	flechas.push_back(Flecha{origen, dir, true, rot, 0.0f});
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
	if (!recursosCargados)
	{
		estadoVolver = Estado::MENU;
		return;
	}

	const float dt = GetFrameTime();

	if (IsKeyPressed(KEY_P))
	{
		enPausa = !enPausa;
		if (enPausa)
			PauseMusicStream(musicaFondo);
		else
			ResumeMusicStream(musicaFondo);
	}

	UpdateMusicStream(musicaFondo);

	if (IsKeyPressed(KEY_ESCAPE))
	{
		StopMusicStream(musicaFondo);
		estadoVolver = Estado::MENU;
		return;
	}

	if (enPausa)
		return;

	Vector2 centroJugador = {
		jugador.posicion.x + (jugador.getFrameRecJug().width / 2.0f),
		jugador.posicion.y + (jugador.getFrameRecJug().height / 2.0f)};

	camara.target = centroJugador;

	jugador.Actualizar(colisionObstaculos);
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

	if (IsKeyPressed(KEY_F))
	{
		armaActual = ArmaSeleccionada::ARCO;
		jugador.setAtaqueHabilitado(false);
	}

	const bool ctrlPresionado = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
	if (timerArco > 0.0f)
		timerArco -= dt;

	if (armaActual == ArmaSeleccionada::ARCO && ctrlPresionado && timerArco <= 0.0f)
	{
		Vector2 dirDisparo = jugador.getDireccionAtaque();
		Vector2 centro = {
			jugador.posicion.x + (jugador.getFrameRecJug().width / 2.0f),
			jugador.posicion.y + (jugador.getFrameRecJug().height / 2.0f)};
		DispararFlecha(centro, dirDisparo);
		timerArco = cooldownArco;
	}

	for (auto &flecha : flechas)
	{
		if (!flecha.activa)
			continue;
		const float avance = velocidadFlecha * dt;
		flecha.posicion.x += flecha.direccion.x * avance;
		flecha.posicion.y += flecha.direccion.y * avance;
		flecha.distanciaRecorrida += avance;

		for (const auto &roca : colisionObstaculos)
		{
			if (CheckCollisionPointRec(flecha.posicion, roca))
			{
				flecha.activa = false;
				break;
			}
		}

		if (!flecha.activa)
			continue;

		for (auto &enemigo : enemigos)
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
	if (mateDisponible && CheckCollisionRecs(hitboxJugador, mateRect))
		AplicarMate();

	for (size_t i = 0; i < empanadas.size();)
	{
		if (CheckCollisionRecs(hitboxJugador, empanadas[i].rect))
		{
			const int curacion = static_cast<int>(ceilf(jugador.getMaxVida() * config.curacionEmpanadaPct));
			jugador.Curar(curacion);
			if (IsAudioDeviceReady() && sonidoEmpanada.frameCount > 0)
				PlaySound(sonidoEmpanada);
			empanadas.erase(empanadas.begin() + static_cast<long long>(i));
			continue;
		}
		++i;
	}

	for (size_t i = 0; i < flechas.size();)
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
		if (mensajeOleadaTimer < 0.0f)
			mensajeOleadaTimer = 0.0f;
	}

	if (esperandoSiguienteOleada)
	{
		timerEntreOleadas -= dt;
		if (timerEntreOleadas <= 0.0f)
		{
			IniciarNuevaOleada();
		}
	}

	ActualizarBuffMate(dt);

	if (jugador.EstaAtacando())
	{
		Arma &arma = jugador.getArma();
		Vector2 dirAtaque = jugador.getDireccionAtaque();
		if (dirAtaque.x != 0.0f || dirAtaque.y != 0.0f)
		{
			dirAtaque = Vector2Normalize(dirAtaque);
			const Rectangle hbJugador = jugador.getHitbox();
			const Vector2 centroJugador{
				hbJugador.x + hbJugador.width / 2.0f,
				hbJugador.y + hbJugador.height / 2.0f};

			for (auto &enemigo : enemigos)
			{
				const Rectangle hbEnemigo = enemigo.getHitbox();
				const Vector2 centroEnemigo{
					hbEnemigo.x + hbEnemigo.width / 2.0f,
					hbEnemigo.y + hbEnemigo.height / 2.0f};

				const float distancia = Vector2Distance(centroJugador, centroEnemigo);
				if (distancia <= arma.getAlcance() && distancia > 0.0f)
				{
					Vector2 vectorAlEnemigo = {centroEnemigo.x - centroJugador.x, centroEnemigo.y - centroJugador.y};
					Vector2 vectorAlEnemigoNorm = Vector2Normalize(vectorAlEnemigo);
					const float dot = Vector2DotProduct(vectorAlEnemigoNorm, dirAtaque);

					bool bloqueado = false;
					for (const auto &roca : colisionObstaculos)
					{
						const Vector2 tl{roca.x, roca.y};
						const Vector2 tr{roca.x + roca.width, roca.y};
						const Vector2 bl{roca.x, roca.y + roca.height};
						const Vector2 br{roca.x + roca.width, roca.y + roca.height};
						Vector2 col;
						if (CheckCollisionLines(centroJugador, centroEnemigo, tl, tr, &col) ||
							CheckCollisionLines(centroJugador, centroEnemigo, tr, br, &col) ||
							CheckCollisionLines(centroJugador, centroEnemigo, br, bl, &col) ||
							CheckCollisionLines(centroJugador, centroEnemigo, bl, tl, &col))
						{
							bloqueado = true;
							break;
						}
					}

					if (!bloqueado && dot > 0.5f)
						enemigo.RecibirDanio(arma.getDanio());
				}
			}
		}
	}

	for (auto &enemigo : enemigos)
	{
		enemigo.Actualizar(jugador.posicion, dt, colisionObstaculos);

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

	for (size_t i = enemigos.size(); i-- > 0;)
	{
		if (!enemigos[i].EstaVivo())
		{
			// Drop de empanada segun configuracion
			if (GetRandomValue(1, 100) <= config.probEmpanada && empanadaTex.id != 0)
			{
				const Vector2 pos = enemigos[i].posicion;
				empanadas.push_back(Empanada{
					Rectangle{pos.x, pos.y, static_cast<float>(empanadaTex.width), static_cast<float>(empanadaTex.height)}});
			}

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
		SpawnearMate();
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
	if (!recursosCargados)
	{
		ClearBackground(BLACK);
		const char *msg = "Error cargando recursos de partida";
		const int fontSize = 36;
		const int ancho = MeasureText(msg, fontSize);
		DrawText(msg, (GetScreenWidth() - ancho) / 2, GetScreenHeight() / 2 - fontSize, fontSize, RED);
		return;
	}

	Vector2 posicionFondo = {
		fmodf(jugador.posicion.x, static_cast<float>(fondo.width)),
		fmodf(jugador.posicion.y, static_cast<float>(fondo.height))};

	for (int i = -2; i <= 2; i++)
	{
		for (int j = -2; j <= 2; j++)
		{
			const Vector2 posicionTile{
				-posicionFondo.x + static_cast<float>(i * fondo.width),
				-posicionFondo.y + static_cast<float>(j * fondo.height)};
			DrawTextureV(fondo, posicionTile, WHITE);
		}
	}

	BeginMode2D(camara);

	for (const auto &roca : rocas)
	{
		const Rectangle src{0, 0, (float)rocaTex.width, (float)rocaTex.height};
		DrawTexturePro(
			rocaTex,
			src,
			Rectangle{roca.x, roca.y, roca.width, roca.height},
			Vector2{0.0f, 0.0f},
			0.0f,
			WHITE);
	}

	for (const auto &cerca : cercasHoriz)
	{
		const Rectangle src{0, 0, (float)cercaTex.width, (float)cercaTex.height};
		DrawTexturePro(
			cercaTex,
			src,
			cerca,
			Vector2{0.0f, 0.0f},
			0.0f,
			WHITE);
	}
	for (const auto &cerca : cercasVert)
	{
		const Rectangle src{0, 0, (float)cercaVertTex.width, (float)cercaVertTex.height};
		DrawTexturePro(
			cercaVertTex,
			src,
			cerca,
			Vector2{0.0f, 0.0f},
			0.0f,
			WHITE);
	}

	if (mateDisponible)
	{
		const Rectangle src{0, 0, (float)mateTex.width, (float)mateTex.height};
		DrawTexturePro(
			mateTex,
			src,
			mateRect,
			Vector2{0.0f, 0.0f},
			0.0f,
			WHITE);
	}

	for (const auto &empanada : empanadas)
	{
		const Rectangle src{0, 0, (float)empanadaTex.width, (float)empanadaTex.height};
		DrawTexturePro(
			empanadaTex,
			src,
			empanada.rect,
			Vector2{0.0f, 0.0f},
			0.0f,
			WHITE);
	}

	for (auto &enemigo : enemigos)
		enemigo.Draw();

	for (auto &flecha : flechas)
	{
		Color color = flecha.activa ? WHITE : Color{200, 200, 200, 200};
		const Rectangle src{0, 0, (float)flechaTex.width, (float)flechaTex.height};
		const float escala = 2.0f;
		const Rectangle dst{
			flecha.posicion.x,
			flecha.posicion.y,
			flechaTex.width * escala,
			flechaTex.height * escala};
		Vector2 origen{dst.width / 2.0f, dst.height / 2.0f};
		DrawTexturePro(flechaTex, src, dst, origen, flecha.rotacion, color);
	}

	jugador.Draw();

	EndMode2D();

	if (mensajeOleadaTimer > 0.0f)
	{
		const int fontSize = 48;
		const char *mensaje = TextFormat("Oleada %d", oleadaActual);
		const int ancho = MeasureText(mensaje, fontSize);
		DrawText(mensaje,
				 static_cast<int>((GetScreenWidth() - ancho) / 2.0f),
				 static_cast<int>(GetScreenHeight() * 0.15f),
				 fontSize,
				 YELLOW);
	}

	hud.Draw();

	if (mateActivo)
	{
		const float iconScale = 1.5f;
		const float iconW = mateTex.width * iconScale;
		const float iconH = mateTex.height * iconScale;
		const Rectangle src{0, 0, (float)mateTex.width, (float)mateTex.height};
		const Rectangle dst{20.0f, 80.0f, iconW, iconH};
		DrawTexturePro(mateTex, src, dst, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
		const char *txt = TextFormat("x2 velocidad: %.1fs", mateTimer);
		DrawText(txt,
				 static_cast<int>(dst.x + iconW + 10.0f),
				 static_cast<int>(dst.y + iconH * 0.5f - 10.0f),
				 20,
				 YELLOW);
	}

	// Iconos de arma (esquina inferior izquierda)
	const float iconScale = 2.0f;
	const float iconSizeArco = iconoArco.width * iconScale;
	const float iconSizeMachete = iconoMachete.width * iconScale;
	const float margen = 16.0f;
	const float baseY = GetScreenHeight() - iconSizeArco - margen;

	const Rectangle srcArco{0, 0, (float)iconoArco.width, (float)iconoArco.height};
	const Rectangle dstArco{margen + iconSizeArco * 0.5f, baseY + iconSizeArco * 0.5f, iconSizeArco, iconSizeArco};
	const Rectangle srcMachete{0, 0, (float)iconoMachete.width, (float)iconoMachete.height};
	const Rectangle dstMachete{margen * 2.0f + iconSizeArco + iconSizeMachete * 0.5f, baseY + iconSizeMachete * 0.5f, iconSizeMachete, iconSizeMachete};

	Color colorArco = (armaActual == ArmaSeleccionada::ARCO) ? WHITE : Color{255, 255, 255, 120};
	Color colorMachete = (armaActual == ArmaSeleccionada::MACHETE) ? WHITE : Color{255, 255, 255, 120};

	DrawTexturePro(iconoArco, srcArco, dstArco, {iconSizeArco * 0.5f, iconSizeArco * 0.5f}, 0.0f, colorArco);
	DrawTexturePro(iconoMachete, srcMachete, dstMachete, {iconSizeMachete * 0.5f, iconSizeMachete * 0.5f}, 0.0f, colorMachete);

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
		const char *msg = "PAUSADO";
		const int fontSizePause = 48;
		const int ancho = MeasureText(msg, fontSizePause);
		DrawText(msg,
				 (GetScreenWidth() - ancho) / 2,
				 (int)(GetScreenHeight() * 0.45f),
				 fontSizePause,
				 YELLOW);
	}
}
