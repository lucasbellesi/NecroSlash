#include <iostream>
#include <raylib.h>
#include "App.h"

int main()
{
    const int ANCHO_PANTALLA = 1280;
    const int ALTURA_PANTALLA = 720;

    App app(ANCHO_PANTALLA, ALTURA_PANTALLA);
    app.Run();
    
    return 0;
}