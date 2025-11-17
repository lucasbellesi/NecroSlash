#include <iostream>
#include <raylib.h>
#include "Juego.h"

int main()
{
    const int ANCHO_PANTALLA = 1920;
    const int ALTURA_PANTALLA = 1080;

    Juego juego(ANCHO_PANTALLA, ALTURA_PANTALLA);
    juego.Run();
    
    return 0;
}