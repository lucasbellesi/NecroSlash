#include "Enemigo.h"

Enemigo::Enemigo(Vector2 pos, Texture2D sheet)
{
    posicion = pos;
    salud = 3;
    velocidad = 60.0f;
    danio = 1;
    hitbox = {0, 0, 0, 0};
    zombie = sheet;
    frameRec = {0.0f, 0.0f, 128.0f, 128.0f};
}

void Enemigo::Actualizar(Vector2 posicionJugador, float dt, const std::vector<Rectangle> &rocas)
{
    auto calcularHitbox = [&](const Vector2 &pos)
    {
        return Rectangle{
            pos.x + 40.0f,
            pos.y + 35.0f,
            frameRec.width - 83.0f,
            frameRec.height - 50.0f};
    };

    Vector2 direccion;

    direccion.x = posicionJugador.x - posicion.x;
    direccion.y = posicionJugador.y - posicion.y;

    float longitud = Vector2Length(direccion);
    if (longitud > 0.0f)
        direccion = Vector2Scale(direccion, 1.0f / longitud);
    else
        direccion = {0.0f, 0.0f};

    Vector2 nuevaPos{
        posicion.x + direccion.x * velocidad * dt,
        posicion.y + direccion.y * velocidad * dt};

    auto colisiona = [&](const Vector2 &pos)
    {
        Rectangle hb = calcularHitbox(pos);
        for (const auto &r : rocas)
            if (CheckCollisionRecs(hb, r))
                return true;
        return false;
    };

    if (!colisiona(nuevaPos))
    {
        posicion = nuevaPos;
    }
    else
    {
        Vector2 soloX{posicion.x + direccion.x * velocidad * dt, posicion.y};
        if (!colisiona(soloX))
            posicion.x = soloX.x;

        Vector2 soloY{posicion.x, posicion.y + direccion.y * velocidad * dt};
        if (!colisiona(soloY))
            posicion.y = soloY.y;
    }

    hitbox = calcularHitbox(posicion);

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

void Enemigo::setSalud(int nuevaSalud)
{
    salud = nuevaSalud;
}

Rectangle Enemigo::getHitbox()
{
    return hitbox;
}

void Enemigo::setVelocidad(float nuevaVelocidad)
{
    velocidad = nuevaVelocidad;
}
