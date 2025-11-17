#include "Configuracion.h"
#include <string>


void Configuracion::Inicializar() {
    botonVolver.boton = {
    (GetScreenWidth() - botonVolver.getAnchoBoton()) / 2.0f,
    (GetScreenHeight() / 2.0f) + (botonVolver.getAltoBoton() * 1.5f + botonVolver.getEspaciado() * 1.5f),
    botonVolver.getAnchoBoton(),
    botonVolver.getAltoBoton()
};
    botonVolver.texto = "VOLVER";
}


void Configuracion::Draw() {
    ClearBackground(BLACK);
    botonVolver.Draw();
}

void Configuracion::volver(Estado &estadoVolver) {
    if (botonVolver.fuePresionado() || IsKeyDown(KEY_ESCAPE))
        estadoVolver = Estado::MENU;
}