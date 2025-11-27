#pragma once
#include "Estado.h"
#include <string>
#include <raylib.h>

class Boton
{
private:
	Color colorRelleno{93, 51, 27, 255};
	Color colorSobreBoton{130, 74, 39, 255};
	Color colorBorde{54, 27, 13, 255};
	Color colorTexto{255, 218, 161, 255 };

	float anchoBoton;
	float altoBoton;
	float espaciado;
	float anchoBorde;
	float tamanoLetra;

public:
	Boton();

	Rectangle boton;
	std::string texto;
	
	void Draw();
	bool sobreBoton();
	bool fuePresionado();

	float getAltoBoton() { return altoBoton; }
	float getAnchoBoton() { return anchoBoton; }
	float getEspaciado() { return espaciado; }
};