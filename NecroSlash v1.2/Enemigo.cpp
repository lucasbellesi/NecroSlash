#include "Enemigo.h"

Enemigo::Enemigo(Vector2 pos, Texture2D sheet)
{
    posicion = pos;
    salud = 3;
    velocidad = 1.0f;
    danio = 1;
	hitbox = { 0, 0, 0, 0 };
    zombie = sheet;
    frameRec = { 0.0f, 0.0f, 128.0f, 128.0f };
}

void Enemigo::Draw()
{
	DrawTextureRec(zombie, frameRec, posicion, WHITE);
}

void Enemigo::Actualizar(Vector2 posicionJugador)
{
    int tolerancia = 20;

    hitbox = {
        posicion.x + tolerancia * 1.75f,
        posicion.y + tolerancia,
        frameRec.width - tolerancia * 3.5f,
        frameRec.height - tolerancia * 1.5f
    };

    Vector2 direccion;

    direccion.x = posicionJugador.x - posicion.x;
    direccion.y = posicionJugador.y - posicion.y;

    direccion = Vector2Normalize(direccion);

    posicion.x += direccion.x * velocidad;
    posicion.y += direccion.y * velocidad;;

	texturaMovimiento(posicionJugador);
}

void Enemigo::texturaMovimiento(Vector2 posicionJugador)
{
    if (posicion.x < posicionJugador.x)
        frameRec.x = 0.0;
    else
        frameRec.x = 128.0;
}

void Enemigo::RecibirDanio(float danio)
{
    this->salud -= danio;
}

bool Enemigo::EstaVivo()
{
    return this->salud > 0;
}

int Enemigo::getSalud()
{
    return this->salud;
}

int Enemigo::getDanio()
{
    return danio;
}

Rectangle Enemigo::getHitbox()
{
    return hitbox;
}