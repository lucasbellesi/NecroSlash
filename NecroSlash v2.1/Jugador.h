#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include "Arma.h"

class Jugador
{
private:
	int vida;
	int vidaMaxima = 5;
	int puntos;
	float velocidad;
	Vector2 movimiento;
	std::string alias;
	Texture2D Carlos;

	float tiempoInvencibleTimer;
	const float TIEMPO_INVENCIBLE = 1.5f;

	Rectangle hitbox;
	Rectangle frameRecJug, frameRecArma;

	Arma arma;
	bool estaAtacando;
	bool ataqueRecienIniciado = false;
	float timerVisualAtaque;
	Vector2 direccionAtaque;
	Vector2 ultimaDireccionAtaque;
	Texture2D Espada;
	bool ataqueHabilitado = true;

public:
	Jugador() = default;
	~Jugador() = default;

	Vector2 posicion;

	void load(Texture2D, Texture2D);
	void Draw();
	void Actualizar(const std::vector<Rectangle>& rocas);

	int getVida();
	int getMaxVida() const { return vidaMaxima; }
	void setPuntos(const int);
	int getPuntos();
	float getVelocidad() const { return velocidad; }
	void setVelocidad(float nuevaVelocidad) { velocidad = nuevaVelocidad; }
	void setAlias(const std::string);
	std::string getAlias();
	Vector2 getDireccionAtaque();

	bool PuedeRecibirDanio();
    bool RecibirDanio(int danio);

	Rectangle getFrameRecJug();
	Rectangle getHitbox();

	void texturaMovimientoJug();

	Arma& getArma();
	bool EstaAtacando();
	bool ConsumirAtaqueRecienIniciado();
	void setAtaqueHabilitado(bool habilitar);
	void Curar(int cantidad);
};
