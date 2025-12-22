# NecroSlash

Juego rogue-lite top-down realizado como Trabajo Practico Integrador de Programacion II (TUP, UTN FRGP). Controlas a Carlos mientras resiste oleadas de no muertos: esquiva, mantente en movimiento y elimina zombies para sumar puntos, desbloqueando cada oleada con pausas cortas.

## Caracteristicas

- Oleadas crecientes: primera con 1 zombie, luego +3 y a partir de la 3ra multiples de 3; cada oleada sube 10% la velocidad y 20% la vida de los zombies. Los spawns son mas robustos y garantizan la cantidad prevista aunque haya rocas cerca.
- Armas: machete cuerpo a cuerpo y arco con 3 flechas recuperables; alternas con Shift y atacas con Ctrl (flechas matan al impactar y caen si no golpean). Iconos y contador en HUD. `F` selecciona directamente el arco.
- HUD con barra de vida suavizada y contador de puntos que aumenta por enemigo abatido.
- Obstaculos: rocas aleatorias bloquean a jugador, zombies y tambien las flechas y ataques cuerpo a cuerpo (pueden usarse como cobertura). El mapa ahora tiene un perimetro de cercas 40x40 tiles que impide salir del area jugable.
- Power-ups: al limpiar una oleada aparece un mate en el centro (x2 velocidad por 30s); cada zombie tiene 20% de probabilidad de soltar una empanada que cura 20% de la vida al recogerla.
- Menu principal con opciones de Jugar, Configuracion, Informacion, Scoreboard y Salir; musica de menu se pausa al entrar a partida y se reanuda al volver.
- Pantalla de configuracion con slider de volumen maestro y toggle de pantalla completa.
- Seccion de informacion con creditos y controles; scoreboard con top 10 y guardado en binario (`Resources/binarios/Scores.bin`).
- Recursos incluidos (texturas, audios, dll de raylib y glfw) para ejecutar la build de ejemplo.

## Controles

- Movimiento: `W`, `A`, `S`, `D`.
- Ataque: `Ctrl` (machete o arco segun arma seleccionada).
- Arma: `Shift` alterna machete/arco. `F` selecciona arco directo (ataque sigue en Ctrl).
- Pausa: `P`.
- Menu/volver: `Esc` (tambien vuelve al menu durante la partida).
- Navegacion de menus: mouse; `Esc` vuelve al menu en Configuracion e Informacion.

## Ejecutar la build incluida

1) Ubicacion: `src/x64/Debug/NecroSlash.exe`.
2) Verifica que junto al exe esten las dll (`raylib.dll`, `glfw3.dll`) y la carpeta `Resources` con subcarpetas `Texturas` y `Audios` (se copian desde `src/Resources` y `src/RuntimeDLLs` al compilar).
3) Ejecuta el exe; se abre en 1680x820. El boton de Configuracion permite alternar pantalla completa y ajustar volumen.

## Compilar desde el codigo fuente

1) Requisitos: Visual Studio 2022 (toolset v143), Windows 10+, y libreria raylib disponible en tu entorno (se usa la version con dll incluida en `x64/Debug`).
2) Abre la solucion `src/NecroSlash.sln`.
3) Selecciona plataforma `x64` y modo `Debug` o `Release`.
4) Asegura que el ejecutable resultante tenga a su lado `raylib.dll`, `glfw3.dll` y la carpeta `Resources` (se copian automaticamente desde `src/Resources` y `src/RuntimeDLLs`; si compilas a otra carpeta, copialas desde ahi).
5) Compila y ejecuta desde Visual Studio o lanzando el exe generado.

## Estructura relevante

- Codigo fuente: `src/*.cpp` y headers asociados.
- Solucion/Proyecto: `src/NecroSlash.sln` y `src/NecroSlash.vcxproj`.
- Build de referencia y assets: `src/x64/Debug/`.

## Equipo

- Lautaro Lamonaca
- Lucas Alejo Bellesi

Muchas gracias por jugar y evaluar NecroSlash.
