#include "Configuracion.h"
#include <string>

void Configuracion::Inicializar()
{
    estaArrastrando = false;

    // SLIDER DE VOLUMEN.
    barra = {
        0,
        0,
        360.0f,
        12.0f};

    colorBarra = {138, 78, 44, 255};
    colorFondo = {64, 36, 20, 255};

    handle.radio = 14.0f;
    handle.color = {255, 218, 161, 255};

    volumenActual = GetMasterVolume();
    valor = volumenActual;
    textoVolumen = "Volumen: %d%%";
    tamanioLetra = 20.0f;

    // BOTON DE CAMBIO A PANTALLA COMPLETA.
    textoToggle = "Pantalla Completa";
    botonToggle =
        {
            0,
            0,
            45,
            45};
    colorBordeBoton = {54, 27, 13, 255};
    colorBotonSeleccionado = {189, 147, 45, 255};

    anchoVentanaPrevio = GetScreenWidth();
    altoVentanaPrevio = GetScreenHeight();
    tieneVentanaPrevia = true;

    // BOTON PARA VOLVER AL MENU.
    botonVolver.boton = {
        0,
        0,
        botonVolver.getAnchoBoton(),
        botonVolver.getAltoBoton()};
    botonVolver.texto = "VOLVER";
}

void Configuracion::Actualizar(Estado &estadoVolver)
{
    mousePos = GetMousePosition();

    // SLIDER DE VOLUMEN.
    handle.x = barra.x + (barra.width * valor);
    handle.y = barra.y + (barra.height / 2.0f);

    Vector2 centroHandle = {handle.x, handle.y};

    if (CheckCollisionPointCircle(mousePos, centroHandle, handle.radio) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        estaArrastrando = true;

    if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        estaArrastrando = false;

    if (estaArrastrando)
    {
        float nuevaX = Clamp(mousePos.x, barra.x, barra.x + barra.width);

        valor = (nuevaX - barra.x) / barra.width;

        SetMasterVolume(valor);
    }

    // BOTON DE CAMBIO A PANTALLA COMPLETA.
    if (CheckCollisionPointRec(mousePos, botonToggle) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if (!IsWindowFullscreen())
        {
            anchoVentanaPrevio = GetScreenWidth();
            altoVentanaPrevio = GetScreenHeight();
            tieneVentanaPrevia = true;

            int monitor = GetCurrentMonitor();
            int anchoMonitor = GetMonitorWidth(monitor);
            int altoMonitor = GetMonitorHeight(monitor);
            SetWindowSize(anchoMonitor, altoMonitor);
            ToggleFullscreen();
        }
        else
        {
            ToggleFullscreen();
            if (tieneVentanaPrevia && anchoVentanaPrevio > 0 && altoVentanaPrevio > 0)
                SetWindowSize(anchoVentanaPrevio, altoVentanaPrevio);
        }
    }

    // BOTON PARA VOLVER AL MENU.
    if (botonVolver.fuePresionado() || IsKeyDown(KEY_ESCAPE))
        estadoVolver = Estado::MENU;
}

void Configuracion::Draw()
{
    ClearBackground(BLACK);

    // SLIDER DE VOLUMEN.
    std::string titulo = "CONFIGURACION";
    const Vector2 tamanioTitulo = MeasureTextEx(GetFontDefault(), titulo.c_str(), 36.0f, 1.0f);
    const Vector2 posicionTitulo{
        GetScreenWidth() / 2 - tamanioTitulo.x / 2,
        GetScreenHeight() * 0.2f - tamanioTitulo.y * 0.5f};

    DrawTextEx(GetFontDefault(), titulo.c_str(), posicionTitulo, 36.0f, 1.0f, handle.color);

    barra.x = (GetScreenWidth() / 2.0f) - 180.0f;
    barra.y = (GetScreenHeight() / 2.0f) - 70.0f;

    DrawRectangleRec(barra, colorFondo);

    DrawRectangleRec({barra.x, barra.y, valor * barra.width, barra.height}, colorBarra);

    DrawCircleV(Vector2{handle.x, handle.y}, handle.radio, handle.color);

    const char *textoVolumenActual = TextFormat(textoVolumen.c_str(), static_cast<int>(valor * 100));
    DrawText(
        textoVolumenActual,
        static_cast<int>(barra.x + ((barra.width / 2) - (MeasureText(textoVolumenActual, static_cast<int>(tamanioLetra)) / 2))),
        static_cast<int>(barra.y + (barra.height * 2)),
        static_cast<int>(tamanioLetra),
        handle.color);

    // BOTON DE CAMBIO A PANTALLA COMPLETA.
    botonToggle.x = barra.x;
    botonToggle.y = barra.y + (barra.height * 5);
    DrawRectangleRec(botonToggle, colorFondo);
    if (IsWindowFullscreen())
        DrawRectangleRec(botonToggle, colorBotonSeleccionado);
    DrawRectangleLinesEx(botonToggle, 10.0f, colorBordeBoton);

    DrawText(textoToggle.c_str(),
             static_cast<int>(botonToggle.x + (botonToggle.width + 20.0f)),
             static_cast<int>(botonToggle.y + ((botonToggle.height / 2) - ((tamanioLetra + 5) / 2))),
             static_cast<int>(tamanioLetra + 5),
             handle.color);

    // BOTON PARA VOLVER AL MENU.
    botonVolver.boton.x = (GetScreenWidth() - botonVolver.getAnchoBoton()) / 2.0f;
    botonVolver.boton.y = (GetScreenHeight() / 2.0f) + (botonVolver.getAltoBoton() * 1.5f + botonVolver.getEspaciado() * 1.5f);
    botonVolver.Draw();
}
