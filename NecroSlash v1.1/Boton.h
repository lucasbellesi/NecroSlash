#pragma once
#include "App.h"

class Boton
{
private:
	Color colorRelleno{93, 51, 27, 255};
	Color colorSobreBoton{130, 74, 39, 255};
	Color colorBorde{54, 27, 13, 255};
	Color colorTexto{255, 218, 161, 255 };

	float textoX[4];    //Array para guardar las ubicaciones en el eje x del texto de los 4 botones.
	float textoY[4];    //Array para guardar las ubicaciones en el eje y del texto de los 4 botones.
	int anchoTexto[4];  //Array para calcular el ancho de cada texto individual.
	int altoTexto;
	float escala;
	float tamanoLetra;

	Rectangle botones[4]; //Array de rectángulos para los 4 botones.
	float anchoBorde = 4.0f;
	float espaciadoTexto = 1.0f;
	float baseTamanoLetra = 28.0f;

	//TAMAÑOS RELATIVOS A LA PANTALLA EXPRESADOS EN PORCENTAJE.
	float anchoBotonRel = 0.25f;
	float altoBotonRel = 0.12f;
	float espaciadoBotonRel = 0.04f;



	const int baseAlto = 720;

	void DetectarCursor(Rectangle);

public:
	void Draw();
	void botonesActivos();
};