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
        boton.x + (boton.width - MeasureText(texto.c_str(), tamanoLetra)) / 2,
        boton.y + (boton.height - tamanoLetra) / 2,
        tamanoLetra,
        colorTexto
    );
}
