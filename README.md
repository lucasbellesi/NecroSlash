# NecroSlash
Juego rogue-lite top-down realizado como Trabajo Practico Integrador de Programacion II (TUP, UTN FRGP). Controlas a Carlos mientras resiste oleadas de no muertos: esquiva, mantente en movimiento y elimina zombies para sumar puntos.

## Caracteristicas
- Bucles de oleadas simples: el jugador se mueve libremente y ataca de forma periodica en la direccion de desplazamiento, eliminando zombies que persiguen activamente.
- HUD con barra de vida suavizada y contador de puntos que aumenta por enemigo abatido.
- Menu principal con opciones de Jugar, Configuracion, Informacion y Salir.
- Pantalla de configuracion con slider de volumen maestro y toggle de pantalla completa.
- Seccion de creditos con integrantes del grupo y agradecimientos.
- Recursos incluidos (texturas, audios, dll de raylib y glfw) para ejecutar la build de ejemplo.

## Controles
- Movimiento: `W`, `A`, `S`, `D`.
- Ataque: automatico cada vez que el arma sale de cooldown, usando la ultima direccion de movimiento.
- Navegacion de menus: mouse; `Esc` vuelve al menu en Configuracion e Informacion.

## Ejecutar la build incluida
1) Ubicacion: `NecroSlash v2.1/x64/Debug/NecroSlash.exe`.
2) Verifica que junto al exe esten las dll (`raylib.dll`, `glfw3.dll`) y la carpeta `Resources` con subcarpetas `Texturas` y `Audios` (ya provistas en esa ruta).
3) Ejecuta el exe; se abre en 1680x820. El boton de Configuracion permite alternar pantalla completa y ajustar volumen.

## Compilar desde el codigo fuente
1) Requisitos: Visual Studio 2022 (toolset v143), Windows 10+, y libreria raylib disponible en tu entorno (se usa la version con dll incluida en `x64/Debug`).
2) Abre la solucion `NecroSlash v2.1/NecroSlash.sln`.
3) Selecciona plataforma `x64` y modo `Debug` o `Release`.
4) Asegura que el ejecutable resultante tenga a su lado `raylib.dll`, `glfw3.dll` y la carpeta `Resources` (copiala desde `x64/Debug/Resources` si compilas a otra carpeta).
5) Compila y ejecuta desde Visual Studio o lanzando el exe generado.

## Estructura relevante
- Codigo fuente: `NecroSlash v2.1/*.cpp` y headers asociados.
- Solucion/Proyecto: `NecroSlash v2.1/NecroSlash.sln` y `NecroSlash v2.1/NecroSlash.vcxproj`.
- Build de referencia y assets: `NecroSlash v2.1/x64/Debug/`.

## Equipo
- Lautaro Lamonaca
- Lucas Alejo Bellesi

Muchas gracias por jugar y evaluar NecroSlash.
