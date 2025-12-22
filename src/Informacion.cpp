#include "Informacion.h"

void Informacion::Inicializar()
{
	botonVolver.boton = {
		(GetScreenWidth() - botonVolver.getAnchoBoton()) / 2.0f,
		(GetScreenHeight() / 2.0f) + (botonVolver.getAltoBoton() * 3.5f + botonVolver.getEspaciado() * 3.5f),
		botonVolver.getAnchoBoton(),
		botonVolver.getAltoBoton()};
	botonVolver.texto = "VOLVER";

	texto[0] = "NecroSlash fue programado";
	texto[1] = "por los participantes del Grupo 24:";
	texto[2] = "Lautaro Lamonaca";
	texto[3] = "Lucas Alejo Bellesi";
	texto[4] = "Controles: WASD moverte, Ctrl atacar";
	texto[5] = "Shift alterna arma, F selecciona arco";
	texto[6] = "P pausa, Esc/menu";
	texto[7] = "Power-ups: mate x2 velocidad, empanada cura 20%";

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

	const int cantidadLineas = 8;
	const float inicioY = (GetScreenHeight() / 2.0f) - (tamanioLetra * (cantidadLineas / 2.0f) + espaciado * (cantidadLineas / 2.0f - 0.5f));
	for (int i = 0; i < cantidadLineas; ++i)
	{
		const int anchoTexto = MeasureText(texto[i].c_str(), tamanioLetra);
		const float x = (GetScreenWidth() / 2.0f) - (anchoTexto / 2.0f);
		const float y = inicioY + i * (tamanioLetra + espaciado);
		DrawText(texto[i].c_str(), static_cast<int>(x), static_cast<int>(y), tamanioLetra, WHITE);
	}

	// Re-centrar el botón en caso de cambio de resolución (ej. fullscreen)
	botonVolver.boton.x = (GetScreenWidth() - botonVolver.getAnchoBoton()) / 2.0f;
	botonVolver.boton.y = (GetScreenHeight() / 2.0f) + (botonVolver.getAltoBoton() * 3.5f + botonVolver.getEspaciado() * 3.5f);

	botonVolver.Draw();
}
