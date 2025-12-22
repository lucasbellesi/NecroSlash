#pragma once
#include <array>
#include <string>
#include <raylib.h>
#include "Boton.h"
#include "Estado.h"

class Scoreboard
{
public:
	Scoreboard() = default;
	~Scoreboard() = default;

	void Inicializar();
	void SetNuevoScore(int score);
	void SetSinScore();
	void Actualizar(Estado &estadoActual);
	void Draw();

private:
	struct Entrada
	{
		char iniciales[4];
		int puntos;
	};

	static constexpr int MAX_ENTRADAS = 10;
	static constexpr const char *ARCHIVO_SCORE = "Resources/binarios/Scores.bin";

	std::array<Entrada, MAX_ENTRADAS> tabla{};
	int scorePendiente = 0;
	std::string inputIniciales;
	bool guardado = false;
	bool hayScorePendiente = false;
	bool bloquearClickTrasGuardar = false;

	Boton botonGuardar;
	Boton botonMenu;
	Boton botonReintentar;

	void Cargar();
	void Guardar();
	void ActualizarInput();
};
