#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "Estado.h"
#include "Jugador.h"
#include "Enemigo.h"
#include "HUD.h"
#include "Boton.h"

class Partida {
public:
	Partida();
	~Partida();

	void Inicializar();
	void Draw();
	void Actualizar(Estado &estadoVolver);


	void SpawnearEnemigo();
	void IniciarNuevaOleada();

private:
	Texture2D fondo, Carlos, Zombie, Espada;
	Sound zombieMuerto, sonidoEspada, sonidoDanoJugador, sonidoMuerteJugador;
	Music musicaFondo;
	Camera2D camara;
	Jugador jugador;
	HUD hud;

	int puntosActual;
	bool jugadorMurio;
	bool musicaCargada = false;
	bool partidaTerminada;
	int puntajeFinal;

	int oleadaActual;
	int enemigosPorOleada;
	int enemigosRestantesPorSpawnear;
	float tiempoEntreOleadas;
	float timerEntreOleadas;
	bool esperandoSiguienteOleada;
	float mensajeOleadaTimer;
	float multiplicadorVelocidad;
	float velocidadBaseEnemigo;

	std::vector<Enemigo> enemigos;

public:
	int getPuntajeFinal() const { return puntajeFinal; }
	bool EstaTerminada() const { return partidaTerminada; }
};
