#include "Scoreboard.h"
#include <algorithm>
#include <fstream>
#include <array>

void Scoreboard::Inicializar()
{
	inputIniciales.clear();
	scorePendiente = 0;
	guardado = false;
	hayScorePendiente = false;

	botonGuardar.texto = "GUARDAR";
	botonGuardar.boton = {0, 0, botonGuardar.getAnchoBoton(), botonGuardar.getAltoBoton()};

	botonMenu.texto = "MENU";
	botonMenu.boton = {0, 0, botonMenu.getAnchoBoton(), botonMenu.getAltoBoton()};

	botonReintentar.texto = "REINTENTAR";
	botonReintentar.boton = {0, 0, botonReintentar.getAnchoBoton(), botonReintentar.getAltoBoton()};

	Cargar();
}

void Scoreboard::SetNuevoScore(int score)
{
	scorePendiente = score;
	inputIniciales.clear();
	guardado = false;
	hayScorePendiente = true;
	bloquearClickTrasGuardar = false;
}

void Scoreboard::SetSinScore()
{
	scorePendiente = 0;
	inputIniciales.clear();
	guardado = true;
	hayScorePendiente = false;
	bloquearClickTrasGuardar = false;
}

void Scoreboard::Cargar()
{
	std::ifstream file(ARCHIVO_SCORE, std::ios::binary);
	if (!file.is_open())
	{
		for (auto &e : tabla)
		{
			e.iniciales[0] = '-';
			e.iniciales[1] = '-';
			e.iniciales[2] = '-';
			e.iniciales[3] = '\0';
			e.puntos = 0;
		}
		return;
	}
	file.read(reinterpret_cast<char *>(tabla.data()), sizeof(Entrada) * tabla.size());
	file.close();
}

void Scoreboard::Guardar()
{
	std::ofstream file(ARCHIVO_SCORE, std::ios::binary | std::ios::trunc);
	if (!file.is_open())
		return;
	file.write(reinterpret_cast<const char *>(tabla.data()), sizeof(Entrada) * tabla.size());
	file.close();
}

void Scoreboard::ActualizarInput()
{
	if (!hayScorePendiente || guardado)
		return;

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

void Scoreboard::Actualizar(Estado &estadoActual)
{
	const float anchoPantalla = static_cast<float>(GetScreenWidth());
	const int fontSize = 32;
	const float panelWidth = std::min(std::max(320.0f, anchoPantalla * 0.35f), anchoPantalla - 120.0f);
	const float panelPadding = 16.0f;
	const float panelHeight = fontSize * MAX_ENTRADAS + panelPadding * 2.0f;
	const float panelY = 110.0f;
	const float margenBotonesGuardar = 30.0f;
	const float margenBotonesGuardado = 40.0f;
	const float yInput = panelY + panelHeight + 80.0f;
	const float yGuardadoTexto = panelY + panelHeight + 60.0f;
	const float yBotonesGuardar = panelY + panelHeight + 140.0f;
	const float yBotonesGuardado = panelY + panelHeight + 120.0f;

	ActualizarInput();

	if (bloquearClickTrasGuardar && !IsMouseButtonDown(MOUSE_LEFT_BUTTON))
	{
		bloquearClickTrasGuardar = false;
	}

	if (!hayScorePendiente)
	{
		botonMenu.texto = "VOLVER";
		botonMenu.boton.x = (anchoPantalla - botonMenu.getAnchoBoton()) / 2.0f;
		botonMenu.boton.y = yBotonesGuardado;
		if (botonMenu.fuePresionado())
			estadoActual = Estado::MENU;
		return;
	}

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
		for (int i = 0; i < MAX_ENTRADAS; ++i)
			buffer[i] = tabla[i];
		buffer[MAX_ENTRADAS] = nueva;

		std::sort(buffer.begin(), buffer.end(), [](const Entrada &a, const Entrada &b)
				  { return a.puntos > b.puntos; });

		for (int i = 0; i < MAX_ENTRADAS; ++i)
			tabla[i] = buffer[i];

		Guardar();
		guardado = true;
		bloquearClickTrasGuardar = true;
	}

	if (!guardado)
	{
		const float totalBotones = botonGuardar.getAnchoBoton() + botonMenu.getAnchoBoton() + margenBotonesGuardar;
		const float inicioX = (anchoPantalla - totalBotones) / 2.0f;

		botonGuardar.boton.x = inicioX;
		botonGuardar.boton.y = yBotonesGuardar;
		botonMenu.boton.x = inicioX + botonGuardar.getAnchoBoton() + margenBotonesGuardar;
		botonMenu.boton.y = yBotonesGuardar;
	}
	else
	{
		const float totalBotones = botonMenu.getAnchoBoton() + botonReintentar.getAnchoBoton() + margenBotonesGuardado;
		const float inicioX = (anchoPantalla - totalBotones) / 2.0f;

		botonMenu.boton.x = inicioX;
		botonMenu.boton.y = yBotonesGuardado;

		botonReintentar.boton.x = inicioX + botonMenu.getAnchoBoton() + margenBotonesGuardado;
		botonReintentar.boton.y = yBotonesGuardado;
	}

	if (guardado)
	{
		if (!bloquearClickTrasGuardar && botonMenu.fuePresionado())
			estadoActual = Estado::MENU;
		if (!bloquearClickTrasGuardar && botonReintentar.fuePresionado())
			estadoActual = Estado::REINICIAR;
	}
	else
	{
		if (!bloquearClickTrasGuardar && botonMenu.fuePresionado())
			estadoActual = Estado::MENU;
	}
}

void Scoreboard::Draw()
{
	ClearBackground(BLACK);

	const float anchoPantalla = static_cast<float>(GetScreenWidth());

	const char *titulo = "HIGHSCORES";
	const int fontSizeTitulo = 48;
	const int anchoTitulo = MeasureText(titulo, fontSizeTitulo);
	DrawText(titulo, static_cast<int>((anchoPantalla - anchoTitulo) / 2.0f), 40, fontSizeTitulo, YELLOW);

	const int fontSize = 32;
	const float panelWidth = std::min(std::max(320.0f, anchoPantalla * 0.35f), anchoPantalla - 120.0f);
	const float panelPadding = 16.0f;
	const float panelHeight = fontSize * MAX_ENTRADAS + panelPadding * 2.0f;
	const float panelX = (anchoPantalla - panelWidth) / 2.0f;
	const float panelY = 110.0f;

	for (int i = 0; i < MAX_ENTRADAS; ++i)
	{
		const float y = panelY + panelPadding + i * (fontSize + 6);
		char linea[64];
		snprintf(linea, sizeof(linea), "%2d. %-3s - %d", i + 1, tabla[i].iniciales, tabla[i].puntos);
		const int anchoLinea = MeasureText(linea, fontSize);
		const float x = panelX + (panelWidth - anchoLinea) / 2.0f;
		DrawText(linea, static_cast<int>(x), static_cast<int>(y), fontSize, WHITE);
	}

	const bool soloLectura = !hayScorePendiente;

	if (soloLectura)
	{
		const char *aviso = "Juega una partida para registrar tu puntaje.";
		const int anchoAviso = MeasureText(aviso, fontSize);
		DrawText(aviso, static_cast<int>((anchoPantalla - anchoAviso) / 2.0f), static_cast<int>(panelY + panelHeight + 60.0f), fontSize, GRAY);

		botonMenu.texto = "VOLVER";
		botonMenu.boton.x = (anchoPantalla - botonMenu.getAnchoBoton()) / 2.0f;
		botonMenu.boton.y = panelY + panelHeight + 120.0f;
		botonMenu.Draw();
		return;
	}

	botonMenu.texto = "MENU";

	if (!guardado)
	{
		const char *prompt = "Ingresa tus iniciales (3 letras):";
		const int anchoPrompt = MeasureText(prompt, fontSize);
		DrawText(prompt, static_cast<int>((anchoPantalla - anchoPrompt) / 2.0f), static_cast<int>(panelY + panelHeight + 40.0f), fontSize, WHITE);

		std::string mostrar = inputIniciales;
		while (static_cast<int>(mostrar.size()) < 3)
			mostrar.push_back('_');
		const int anchoInput = MeasureText(mostrar.c_str(), fontSizeTitulo);
		DrawText(mostrar.c_str(), static_cast<int>((anchoPantalla - anchoInput) / 2.0f), static_cast<int>(panelY + panelHeight + 80.0f), fontSizeTitulo, YELLOW);

		const float margenBotones = 30.0f;
		botonGuardar.boton.y = panelY + panelHeight + 140.0f;
		botonMenu.boton.y = botonGuardar.boton.y;

		const float totalBotones = botonGuardar.getAnchoBoton() + botonMenu.getAnchoBoton() + margenBotones;
		const float inicioX = (anchoPantalla - totalBotones) / 2.0f;

		botonGuardar.boton.x = inicioX;
		botonMenu.boton.x = inicioX + botonGuardar.getAnchoBoton() + margenBotones;

		botonGuardar.Draw();
		botonMenu.Draw();
	}
	else
	{
		const char *guardadoTxt = "Guardado!";
		const int ancho = MeasureText(guardadoTxt, fontSize);
		DrawText(guardadoTxt, static_cast<int>((anchoPantalla - ancho) / 2.0f), static_cast<int>(panelY + panelHeight + 60.0f), fontSize, GREEN);

		const float margenBotones = 40.0f;
		botonMenu.boton.y = panelY + panelHeight + 120.0f;
		botonReintentar.boton.y = botonMenu.boton.y;

		const float totalBotones = botonMenu.getAnchoBoton() + botonReintentar.getAnchoBoton() + margenBotones;
		const float inicioX = (anchoPantalla - totalBotones) / 2.0f;

		botonMenu.boton.x = inicioX;
		botonReintentar.boton.x = inicioX + botonMenu.getAnchoBoton() + margenBotones;

		botonMenu.Draw();
		botonReintentar.Draw();
	}
}
