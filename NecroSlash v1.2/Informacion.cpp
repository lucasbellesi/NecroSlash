#include "Informacion.h"

void Informacion::Inicializar()
{
	btnW = 200;
	btnH = 40;
	btnX = GetScreenWidth() / 2 - btnW / 2;
	btnY = GetScreenHeight() - btnH - 20;
}

void Informacion::Actualizar(Estado &estadoVolver)
{
	if (IsKeyPressed(KEY_ESCAPE))
	{
		estadoVolver = Estado::MENU;
	}
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), btnRec))
		estadoVolver = Estado::MENU;
}

void Informacion::Draw()
{
	ClearBackground(BLACK);

	btnRec = { (float)btnX, (float)btnY, (float)btnW, (float)btnH };
	DrawRectangleRec(btnRec, ORANGE);
}