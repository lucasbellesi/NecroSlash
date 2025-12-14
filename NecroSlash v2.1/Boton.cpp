#include "Boton.h"
#include <string>


Boton::Boton()
{
    anchoBoton = 300.0f;
    altoBoton = 75.0f;
    espaciado = 22.0f;
	anchoBorde = 5.0f;
	tamanoLetra = 28.0f;
}

bool Boton::sobreBoton()
{
    return CheckCollisionPointRec(GetMousePosition(), boton);
}

bool Boton::fuePresionado()
{
    return sobreBoton() && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

void Boton::Draw()
{
    DrawRectangleRec(boton, sobreBoton() ? colorSobreBoton : colorRelleno);
    DrawRectangleLinesEx(boton, anchoBorde, colorBorde);
    DrawText(
        texto.c_str(),
        static_cast<int>(boton.x + (boton.width - static_cast<float>(MeasureText(texto.c_str(), static_cast<int>(tamanoLetra)))) / 2.0f),
        static_cast<int>(boton.y + (boton.height - tamanoLetra) / 2.0f),
        static_cast<int>(tamanoLetra),
        colorTexto
    );
}
