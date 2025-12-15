#pragma once
#include <raylib.h>
#include <string>
#include "Estado.h"
#include "Boton.h"

class Informacion
{
private:
	Boton botonVolver;
	std::string texto[6];
	int tamanioLetra;
	int espaciado;

public:
	Informacion() = default;
	~Informacion() = default;

	void Inicializar();
	void Actualizar(Estado &estadoVolver);
	void Draw();

};
