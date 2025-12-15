#pragma once
#include <raylib.h>
#include <raymath.h>
#include <vector>

class Enemigo 
{
private:
	Rectangle hitbox, frameRec;
	int salud;
	float velocidad;
	int danio;
	Texture2D zombie;

public:
	Vector2 posicion;

	Enemigo(Vector2, Texture2D);
	~Enemigo() = default;

	void Draw();
	void Actualizar(Vector2 jugadorPosicion, float dt, const std::vector<Rectangle>& rocas);

	void texturaMovimiento(Vector2);

	int getSalud();
	int getDanio();
	Rectangle getHitbox();
	void setVelocidad(float nuevaVelocidad);
	void setSalud(int nuevaSalud);

	void RecibirDanio(int danio);
	bool EstaVivo();
};
