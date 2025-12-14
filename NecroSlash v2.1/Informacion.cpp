#include "Informacion.h"

void Informacion::Inicializar()
{
	botonVolver.boton = {
	(GetScreenWidth() - botonVolver.getAnchoBoton()) / 2.0f,
	(GetScreenHeight() / 2.0f) + (botonVolver.getAltoBoton() * 3.5f + botonVolver.getEspaciado() * 3.5f),
	botonVolver.getAnchoBoton(),
	botonVolver.getAltoBoton()
	};
	botonVolver.texto = "VOLVER";

	texto[0] = "NecroSlash fue programado por los participantes del Grupo 24:";
	texto[1] = "Lautaro Lamonaca";
	texto[2] = "Lucas Alejo Bellesi";
	texto[3] = "Muchas gracias por jugarlo.";
	texto[4] = "Espero lo hayas disfrutado!";

	tamanioLetra = 54;
	espaciado = 4;
}

void Informacion::Actualizar(Estado &estadoVolver)
{
	if (botonVolver.fuePresionado() || IsKeyDown(KEY_ESCAPE))
		estadoVolver = Estado::MENU;
}

void Informacion::Draw()
{
	ClearBackground(BLACK);

	DrawText(
		texto[0].c_str(),
		static_cast<int>(GetScreenWidth() / 2 - (MeasureText(texto[0].c_str(), tamanioLetra) / 2)),
		static_cast<int>(GetScreenHeight() / 2 - (tamanioLetra * 3 + espaciado * 1.5f)),
		tamanioLetra,
		WHITE
	);

	DrawText(
		texto[1].c_str(),
		static_cast<int>(GetScreenWidth() / 2 - (MeasureText(texto[1].c_str(), tamanioLetra) / 2)),
		static_cast<int>(GetScreenHeight() / 2 - (tamanioLetra * 2 + espaciado * 1.0f)),
		tamanioLetra,
		WHITE
	);

	DrawText(
		texto[2].c_str(),
		static_cast<int>(GetScreenWidth() / 2 - (MeasureText(texto[2].c_str(), tamanioLetra) / 2)),
		static_cast<int>(GetScreenHeight() / 2 - (tamanioLetra * 1 + espaciado * 0.5f)),
		tamanioLetra,
		WHITE
	);

	DrawText(
		texto[3].c_str(),
		static_cast<int>(GetScreenWidth() / 2 - (MeasureText(texto[3].c_str(), tamanioLetra) / 2)),
		static_cast<int>(GetScreenHeight() / 2 + (tamanioLetra * 2 + espaciado * 1.0f)),
		tamanioLetra,
		WHITE
	);

	DrawText(
		texto[4].c_str(),
		static_cast<int>(GetScreenWidth() / 2 - (MeasureText(texto[4].c_str(), tamanioLetra) / 2)),
		static_cast<int>(GetScreenHeight() / 2 + (tamanioLetra * 3 + espaciado * 1.5f)),
		tamanioLetra,
		WHITE
	);

	botonVolver.Draw();
}
