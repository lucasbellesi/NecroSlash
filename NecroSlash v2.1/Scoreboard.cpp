#include "Scoreboard.h"
#include <algorithm>
#include <fstream>
#include <array>

void Scoreboard::Inicializar()
{
	inputIniciales.clear();
	scorePendiente = 0;
	guardado = false;

	botonGuardar.texto = "GUARDAR";
	botonGuardar.boton = { 0,0, botonGuardar.getAnchoBoton(), botonGuardar.getAltoBoton() };

	botonMenu.texto = "MENU";
	botonMenu.boton = { 0,0, botonMenu.getAnchoBoton(), botonMenu.getAltoBoton() };

	botonReintentar.texto = "REINTENTAR";
	botonReintentar.boton = { 0,0, botonReintentar.getAnchoBoton(), botonReintentar.getAltoBoton() };

	Cargar();
}

void Scoreboard::SetNuevoScore(int score)
{
	scorePendiente = score;
	inputIniciales.clear();
	guardado = false;
}

void Scoreboard::Cargar()
{
	std::ifstream file(ARCHIVO_SCORE, std::ios::binary);
	if (!file.is_open())
	{
		for (auto& e : tabla)
		{
			e.iniciales[0] = '-';
			e.iniciales[1] = '-';
			e.iniciales[2] = '-';
			e.iniciales[3] = '\0';
			e.puntos = 0;
		}
		return;
	}
	file.read(reinterpret_cast<char*>(tabla.data()), sizeof(Entrada) * tabla.size());
	file.close();
}

void Scoreboard::Guardar()
{
	std::ofstream file(ARCHIVO_SCORE, std::ios::binary | std::ios::trunc);
	if (!file.is_open()) return;
	file.write(reinterpret_cast<const char*>(tabla.data()), sizeof(Entrada) * tabla.size());
	file.close();
}

void Scoreboard::ActualizarInput()
{
	int key = GetKeyPressed();
	if (key >= KEY_A && key <= KEY_Z)
	{
		if (static_cast<int>(inputIniciales.size()) < 3)
		{
			char letra = static_cast<char>('A' + (key - KEY_A));
			inputIniciales.push_back(letra);
		}
	}
	if (IsKeyPressed(KEY_BACKSPACE) && !inputIniciales.empty())
	{
		inputIniciales.pop_back();
	}
}

void Scoreboard::Actualizar(Estado& estadoActual)
{
	ActualizarInput();

	const bool listoParaGuardar = static_cast<int>(inputIniciales.size()) == 3 && !guardado;

	if (listoParaGuardar && (botonGuardar.fuePresionado() || IsKeyPressed(KEY_ENTER)))
	{
		Entrada nueva{};
		nueva.iniciales[0] = inputIniciales[0];
		nueva.iniciales[1] = inputIniciales[1];
		nueva.iniciales[2] = inputIniciales[2];
		nueva.iniciales[3] = '\0';
		nueva.puntos = scorePendiente;

		// Insertar ordenado por puntaje descendente
		std::array<Entrada, MAX_ENTRADAS + 1> buffer{};
		for (int i = 0; i < MAX_ENTRADAS; ++i) buffer[i] = tabla[i];
		buffer[MAX_ENTRADAS] = nueva;

		std::sort(buffer.begin(), buffer.end(), [](const Entrada& a, const Entrada& b) {
			return a.puntos > b.puntos;
			});

		for (int i = 0; i < MAX_ENTRADAS; ++i) tabla[i] = buffer[i];

		Guardar();
		guardado = true;
	}

	if (!guardado)
	{
		botonGuardar.boton.x = (GetScreenWidth() - botonGuardar.getAnchoBoton()) / 2.0f;
		botonGuardar.boton.y = GetScreenHeight() - 100.0f;
	}
	else
	{
		botonMenu.boton.x = (GetScreenWidth() / 2.0f) - botonMenu.getAnchoBoton() - botonMenu.getEspaciado();
		botonMenu.boton.y = GetScreenHeight() - 120.0f;

		botonReintentar.boton.x = (GetScreenWidth() / 2.0f) + botonReintentar.getEspaciado();
		botonReintentar.boton.y = GetScreenHeight() - 120.0f;
	}

	if (guardado)
	{
		if (botonMenu.fuePresionado())
			estadoActual = Estado::MENU;
		if (botonReintentar.fuePresionado())
			estadoActual = Estado::REINICIAR;
	}
}

void Scoreboard::Draw()
{
	ClearBackground(BLACK);

	const char* titulo = "HIGHSCORES";
	const int fontSizeTitulo = 48;
	const int anchoTitulo = MeasureText(titulo, fontSizeTitulo);
	DrawText(titulo, (GetScreenWidth() - anchoTitulo) / 2, 40, fontSizeTitulo, YELLOW);

	const int fontSize = 32;
	const int startY = 120;
	for (int i = 0; i < MAX_ENTRADAS; ++i)
	{
		const int y = startY + i * (fontSize + 6);
		const std::string linea = std::to_string(i + 1) + ". " + tabla[i].iniciales + std::string(" - ") + std::to_string(tabla[i].puntos);
		DrawText(linea.c_str(), 200, y, fontSize, WHITE);
	}

	if (!guardado)
	{
		const char* prompt = "Ingresa tus iniciales (3 letras):";
		const int anchoPrompt = MeasureText(prompt, fontSize);
		DrawText(prompt, (GetScreenWidth() - anchoPrompt) / 2, GetScreenHeight() - 220, fontSize, WHITE);

		std::string mostrar = inputIniciales;
		while (static_cast<int>(mostrar.size()) < 3) mostrar.push_back('_');
		const int anchoInput = MeasureText(mostrar.c_str(), fontSizeTitulo);
		DrawText(mostrar.c_str(), (GetScreenWidth() - anchoInput) / 2, GetScreenHeight() - 170, fontSizeTitulo, YELLOW);

		botonGuardar.boton.x = (GetScreenWidth() - botonGuardar.getAnchoBoton()) / 2.0f;
		botonGuardar.boton.y = GetScreenHeight() - 100.0f;
		botonGuardar.Draw();
	}
	else
	{
		const char* guardadoTxt = "Guardado!";
		const int ancho = MeasureText(guardadoTxt, fontSize);
		DrawText(guardadoTxt, (GetScreenWidth() - ancho) / 2, GetScreenHeight() - 220, fontSize, GREEN);

		botonMenu.boton.x = (GetScreenWidth() / 2.0f) - botonMenu.getAnchoBoton() - botonMenu.getEspaciado();
		botonMenu.boton.y = GetScreenHeight() - 120.0f;
		botonMenu.Draw();

		botonReintentar.boton.x = (GetScreenWidth() / 2.0f) + botonReintentar.getEspaciado();
		botonReintentar.boton.y = GetScreenHeight() - 120.0f;
		botonReintentar.Draw();
	}
}
