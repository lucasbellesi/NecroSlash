#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>
#include "Estado.h"
#include "Jugador.h"
#include "Enemigo.h"
#include "HUD.h"
#include "Boton.h"

class Partida
{
public:
	Partida();
	~Partida();

	void Inicializar();
	void Draw();
	void Actualizar(Estado &estadoVolver);

	void SpawnearEnemigo();
	void IniciarNuevaOleada();
	void DescargarRecursos();

private:
	enum class ArmaSeleccionada
	{
		MACHETE,
		ARCO
	};

	struct BalanceConfig
	{
		int probEmpanada = 20;
		float curacionEmpanadaPct = 0.20f;
		float mateDuracionSeg = 30.0f;
		float mateVelocidadMultiplicador = 2.0f;
	};

	Texture2D fondo, Carlos, Zombie, Espada;
	Texture2D iconoArco, iconoMachete;
	Texture2D flechaTex;
	Texture2D rocaTex;
	Texture2D cercaTex;
	Texture2D cercaVertTex;
	Texture2D mateTex;
	Texture2D empanadaTex;
	Sound zombieMuerto, sonidoEspada, sonidoDanoJugador, sonidoMuerteJugador;
	Sound sonidoMate;
	Sound sonidoEmpanada;
	Music musicaFondo;
	bool recursosCargados = false;
	Camera2D camara;
	Jugador jugador;
	HUD hud;
	std::vector<Rectangle> rocas;
	std::vector<Rectangle> cercasHoriz;
	std::vector<Rectangle> cercasVert;
	std::vector<Rectangle> colisionObstaculos;
	Rectangle mateRect{};
	struct Empanada
	{
		Rectangle rect;
	};
	std::vector<Empanada> empanadas;
	float mapaMinX = 0.0f;
	float mapaMaxX = 0.0f;
	float mapaMinY = 0.0f;
	float mapaMaxY = 0.0f;
	float tamCercaHorX = 0.0f;
	float tamCercaHorY = 0.0f;
	float tamCercaVertX = 0.0f;
	float tamCercaVertY = 0.0f;
	float velocidadJugadorBase = 0.0f;
	BalanceConfig config;

	int puntosActual;
	bool jugadorMurio;
	bool partidaTerminada;
	int puntajeFinal;

	ArmaSeleccionada armaActual;
	bool enPausa = false;
	bool mateDisponible = false;
	bool mateActivo = false;
	float mateTimer = 0.0f;

	int oleadaActual;
	int enemigosPorOleada;
	int enemigosRestantesPorSpawnear;
	float tiempoEntreOleadas;
	float timerEntreOleadas;
	bool esperandoSiguienteOleada;
	float mensajeOleadaTimer;
	float multiplicadorVelocidad;
	float multiplicadorVida;
	float velocidadBaseEnemigo;
	int saludBaseEnemigo = 3;
	float cooldownArco = 0.4f;
	float timerArco = 0.0f;

	std::vector<Enemigo> enemigos;
	struct Flecha
	{
		Vector2 posicion;
		Vector2 direccion;
		bool activa;
		float rotacion;
		float distanciaRecorrida;
	};
	std::vector<Flecha> flechas;
	int flechasMaximas;
	int flechasDisponibles;
	float velocidadFlecha;

	void DispararFlecha(const Vector2 &origen, const Vector2 &direccion);
	void GenerarRocas();
	void GenerarCercas();
	void RefrescarColisionObstaculos();
	bool ColisionaConObstaculos(const Rectangle &rect) const;
	void SpawnearMate();
	void AplicarMate();
	void ActualizarBuffMate(float dt);

public:
	int getPuntajeFinal() const { return puntajeFinal; }
	bool EstaTerminada() const { return partidaTerminada; }
	bool EstaLista() const { return recursosCargados; }
};
