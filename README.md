# TOTOPO STRIKE!

Futbol 2D como una mezcla entre futbol y billar: cada equipo tiene 3 totopos. En cada ronda
un jugador planea los tiros de sus totopos (0 a 3), luego el otro, y al final
todas las fichas se mueven al mismo tiempo. Los hongos de las esquinas rebotan con impulso extra. Gana el primero en anotar 3 goles; si se llega a 50 jugadas, gana quien lleve mas goles o queda empate.
Proyecto final de Programacion Orientada a Objetos, hecho con C++17 y [raylib](https://www.raylib.com/).

## Menu

- **JUGAR:** escribes el nombre de cada equipo y empieza el partido 1 contra 1.
- **INSTRUCCIONES:** objetivo, turnos y controles.
- **CONFIGURACION:** controles, pantalla completa y pixelado (no, x1.1, x1.5, x2, x3). El pixelado afecta a las imagenes y a los botones; las letras siempre se ven nitidas.
- **SALIR**

## Modo de juego

Solo 1 contra 1 en la misma computadora. Antes de cada turno se avisa para que el rival se voltee o se tape los ojos: la primera vez de cada jugador con una pantalla y un boton, despues con un letrero de 3 segundos; cuando los dos ya planearon, todas las fichas se mueven al mismo tiempo.

## Controles

Todo se juega con el mouse:

- **Planear un tiro:** click en uno de tus totopos y arrastra. La punta de la flecha marca hacia donde y que tan fuerte sale.
- **Cambiar un tiro:** vuelve a arrastrar ese totopo.
- **Terminar turno:** `ENTER` o el boton TERMINAR TURNO.
- **Pausa:** `ESC`. Ahi se ajusta el volumen de musica y efectos (W/S elegir, A/D volumen) y se puede ir al menu.

Hay 25 segundos para planear; al acabarse, cuenta lo que alcanzaste a planear.

**Pantalla:** el juego se dibuja a 1920x1080 (1080p). `F11` o la opcion PANTALLA COMPLETA de Configuracion cambian entre ventana y pantalla completa; la ventana tambien se puede redimensionar.

**Filtro pixelado:** `F2` o Configuracion: NO, x1.1, x1.5, x2, x3. Solo pixela sprites, cancha, fondos, papel picado y logo.

## Personalizar

- **Fondo del partido:** `assets/fondo_juego.png` (o .jpg).
- **Logo de la portada:** `assets/logo.png` (PNG con fondo transparente).
- **Fuentes propias:** `assets/fonts/titulo.ttf` y `assets/fonts/texto.ttf`.
- **Musica:** `assets/audio/musica_menu` para los menus y la carpeta `assets/audio/partido/` con las canciones del partido (suenan seguidas y en orden aleatorio).
- **Efectos:** `assets/audio/` (golpe, rebote, lanzar, gol, click en .ogg, .mp3 o .wav).
- **Fondo del menu:** una foto en `assets/fondo_menu.png` o un video convertido a cuadros en `assets/menu/video/`.

Cada carpeta trae un `LEEME.txt` con los detalles. Despues de agregar archivos, vuelve a compilar.

## Requisitos

- CMake 3.14 o superior
- Compilador de C++17 (GCC, Clang o MSVC)
- Git (CMake descarga raylib 5.5 si no lo tienes instalado)

## Compilar y ejecutar

```bash
git clone https://github.com/1meseguer/poo-juego.git
cd poo-juego
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Ejecutar:

- Windows (MinGW): `.\build\totopo_strike.exe`
- Linux / macOS: `./build/totopo_strike`

Los sprites estan en `assets/` y CMake los copia junto al ejecutable. Si falta
alguna imagen, el juego dibuja circulos de color en su lugar y sigue funcionando.

## Estructura

```
codigo/
  nucleo/     Juego (ventana y ciclo), Estado (base de pantallas), Audio, rutas de assets
  entidades/  Entidad (base abstracta), Ficha, Balon
  logica/     Campo, Fisica, Marcador, Apuntar, Partida (reglas y turnos)
  control/    Controlador (base abstracta) y ControladorHumano
  vista/      Dibujo del partido, botones, texto, fuentes, imagenes, pixelado y fondos
  estados/    Menu, Nuevo partido, Configuracion, Instrucciones, Partido, Fin
assets/       Imagenes, fuentes, audio y fondos (cada carpeta trae un LEEME.txt)
```

Consulta `GUIA_EQUIPO.md` para ver como esta hecho el codigo y la guia de defensa de POO.
