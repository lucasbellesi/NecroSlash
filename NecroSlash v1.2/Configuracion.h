#pragma once
#include <raylib.h>
#include "Estado.h"
#include "Boton.h"

class Configuracion
{
private:
	Boton botonVolver;

public:
	Configuracion() = default;
	~Configuracion() = default;

	void Inicializar();
	void Draw();

	void volver(Estado &estadoVolver);
};