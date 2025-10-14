#include "Boton.h"
#include <string>




void Boton::Draw() {
    int ventanaW = GetScreenWidth();
    int ventanaH = GetScreenHeight();

    float anchoBoton = ventanaW * anchoBotonRel;
    float altoBoton = ventanaH * altoBotonRel;
    float espaciado = ventanaH * espaciadoBotonRel;


    escala = (float)GetScreenHeight() / baseAlto; //Se calcula la escala dependiendo de la resolución actual del juego.
    tamanoLetra = baseTamanoLetra * escala;       //Con la escala buscamos el tamaño de la letra.
    altoTexto = (int)tamanoLetra;   //Guardamos el tamaño de la letra en otra variable para no confundir en los calculos.

    const std::string textos[4] = { {"NUEVO JUEGO"}, {"CONFIGURACION"}, {"INFORMACION"}, {"SALIR"}};

    float centroX = (ventanaW - anchoBoton) / 2.0f; //Se calcula el medio de la pantalla en el eje X.
    float centroY = ventanaH / 2.0f;                //Se calcula el medio de la pantalla en el eje Y.

    //Array de rectángulo para los 4 botones.
    botones[0] = { centroX, centroY - (altoBoton * 1.5f + espaciado * 1.5f), anchoBoton, altoBoton };
    botones[1] = { centroX, centroY - (altoBoton / 2 + espaciado / 2), anchoBoton, altoBoton };
    botones[2] = { centroX, centroY + (altoBoton / 2 + espaciado / 2), anchoBoton, altoBoton };
    botones[3] = { centroX, centroY + (altoBoton * 1.5f + espaciado * 1.5f), anchoBoton, altoBoton };


    //Bucle para calcular la posición del texto en cada botón.
	for (int i = 0; i < 4; i++) {
        anchoTexto[i] = MeasureText(textos[i].c_str(), (int)tamanoLetra);
		textoX[i] = botones[i].x + (botones[i].width - anchoTexto[i]) / 2;  //Se usa el [0,0] del boton y se le suma la diferencia del ancho del boton y el ancho del texto a la mitad.
        textoY[i] = botones[i].y + (botones[i].height - altoTexto) / 2;     //Se usa el [0,0] del boton y se le suma la diferencia del alto del boton y el alto del texto a la mitad.
   	}

	//BUCLE PARA DIBUJAR LOS BOTONES.
    for (int x = 0; x < 4; x++)
    {
        DetectarCursor(botones[x]);
        DrawRectangleLinesEx(botones[x], anchoBorde, colorBorde);
        DrawText(textos[x].c_str(), textoX[x], textoY[x], (int)tamanoLetra, colorTexto);
    }
}

void Boton::DetectarCursor(Rectangle boton) {
	Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, boton))
    {
        DrawRectangleRec(boton, colorSobreBoton);
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {  // Accion al presionar el boton

		}
    }
    else
        DrawRectangleRec(boton, colorRelleno);
}

void Boton::botonesActivos() {
    Vector2 mouse = GetMousePosition();
    bool botonPresionado[4];
    for (int i = 0; i < 4; i++)
    {
        botonPresionado[i] = CheckCollisionPointRec(mouse, botones[i]);
    }
	
}