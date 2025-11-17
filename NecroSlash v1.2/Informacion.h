#pragma once
#include "Estado.h"
#include <raylib.h>

class Informacion
{
private:
	Rectangle btnRec;
	int btnW, btnH, btnX, btnY;

public:
	Informacion() = default;
	~Informacion() = default;

	void Inicializar();
	void Actualizar(Estado &estadoVolver);
	void Draw();

};