# NecroSlash

Juego rogue-lite top-down realizado como Trabajo Práctico Integrador de Programación II (TUP, UTN FRGP). Controlas a Carlos mientras resiste oleadas de no muertos: esquiva, mantente en movimiento y elimina zombies para sumar puntos, desbloqueando cada oleada con pausas cortas.

## Características

- Oleadas crecientes: primera con 1 zombie, luego +3 y a partir de la 3ra múltiples de 3; cada oleada sube 10% la velocidad y 20% la vida de los zombies.
- Armas: machete cuerpo a cuerpo y arco con 3 flechas recuperables; alternas con Shift y atacas con Ctrl (flechas matan al impactar y caen si no golpean). Iconos y contador en HUD.
- HUD con barra de vida suavizada y contador de puntos que aumenta por enemigo abatido.
- Obstáculos: rocas aleatorias bloquean a jugador y zombies.
- Menú principal con opciones de Jugar, Configuración, Información, Scoreboard y Salir; música de menú se pausa al entrar a partida y se reanuda al volver.
- Pantalla de configuración con slider de volumen maestro y toggle de pantalla completa.
- Sección de información con créditos y controles; scoreboard con top 10 y guardado en binario (Scores.bin).
- Recursos incluidos (texturas, audios, dll de raylib y glfw) para ejecutar la build de ejemplo.

## Controles

- Movimiento: `W`, `A`, `S`, `D`.
- Ataque: `Ctrl` (machete o arco según arma seleccionada).
- Arma: `Shift` alterna machete/arco. `F` selecciona arco directo (ataque sigue en Ctrl).
- Pausa: `P`.
- Menú/volver: `Esc`.
- Navegación de menús: mouse; `Esc` vuelve al menú en Configuración e Información.

## Ejecutar la build incluida

1) Ubicación: `NecroSlash v2.1/x64/Debug/NecroSlash.exe`.
2) Verifica que junto al exe estén las dll (`raylib.dll`, `glfw3.dll`) y la carpeta `Resources` con subcarpetas `Texturas` y `Audios` (ya provistas en esa ruta).
3) Ejecuta el exe; se abre en 1680x820. El botón de Configuración permite alternar pantalla completa y ajustar volumen.

## Compilar desde el código fuente

1) Requisitos: Visual Studio 2022 (toolset v143), Windows 10+, y librería raylib disponible en tu entorno (se usa la versión con dll incluida en `x64/Debug`).
2) Abre la solución `NecroSlash v2.1/NecroSlash.sln`.
3) Selecciona plataforma `x64` y modo `Debug` o `Release`.
4) Asegura que el ejecutable resultante tenga a su lado `raylib.dll`, `glfw3.dll` y la carpeta `Resources` (cópiala desde `x64/Debug/Resources` si compilas a otra carpeta).
5) Compila y ejecuta desde Visual Studio o lanzando el exe generado.

## Estructura relevante

- Código fuente: `NecroSlash v2.1/*.cpp` y headers asociados.
- Solución/Proyecto: `NecroSlash v2.1/NecroSlash.sln` y `NecroSlash v2.1/NecroSlash.vcxproj`.
- Build de referencia y assets: `NecroSlash v2.1/x64/Debug/`.

## Equipo

- Lautaro Lamonaca
- Lucas Alejo Bellesi

Muchas gracias por jugar y evaluar NecroSlash.
