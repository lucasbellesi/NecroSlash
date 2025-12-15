#include "Enemigo.h"

Enemigo::Enemigo(Vector2 pos, Texture2D sheet)
{
    posicion = pos;
    salud = 3;
    velocidad = 60.0f;
    danio = 1;
	hitbox = { 0, 0, 0, 0 };
    zombie = sheet;
    frameRec = { 0.0f, 0.0f, 128.0f, 128.0f };
}

void Enemigo::Actualizar(Vector2 posicionJugador, float dt)
{
    hitbox = {
        posicion.x + 40.0f,
        posicion.y + 35.0f,
        frameRec.width - 83.0f,
        frameRec.height - 50.0f
    };

    Vector2 direccion;

    direccion.x = posicionJugador.x - posicion.x;
    direccion.y = posicionJugador.y - posicion.y;

    float longitud = Vector2Length(direccion);
    if (longitud > 0.0f)
        direccion = Vector2Scale(direccion, 1.0f / longitud);
    else
        direccion = { 0.0f, 0.0f };

    posicion.x += direccion.x * velocidad * dt;
    posicion.y += direccion.y * velocidad * dt;

	texturaMovimiento(posicionJugador);
}

void Enemigo::Draw()
{
	DrawTextureRec(zombie, frameRec, posicion, WHITE);
}

void Enemigo::texturaMovimiento(Vector2 posicionJugador)
{
    if (posicion.x < posicionJugador.x)
        frameRec.x = 0.0;
    else
        frameRec.x = 128.0;
}

void Enemigo::RecibirDanio(int danio)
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

void Enemigo::setVelocidad(float nuevaVelocidad)
{
    velocidad = nuevaVelocidad;
}
