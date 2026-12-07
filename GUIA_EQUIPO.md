# Guia del equipo: como esta hecho el codigo y como defenderlo

## 1. Mapa de carpetas

```
codigo/
  main.cpp              Crea el Juego y abre el menu
  nucleo/               Lo que es de todo el juego
    juego.*             Ventana, ciclo principal, pantalla actual, pantalla completa y pixelado
    estado.h            Clase base abstracta de cada pantalla
    audio.*             Musica y efectos (RAII)
    pantalla.h          Tamano logico (1280x720) y tamano real de dibujo (1920x1080)
    rutas.*             Busca archivos dentro de assets/
  entidades/            Objetos fisicos de la cancha
    entidad.*           Clase base abstracta (posicion, velocidad, masa, friccion)
    ficha.*             Un totopo (hereda de Entidad)
    balon.*             El balon (hereda de Entidad, agrega estela)
    rebotador.*         Hongo fijo de las esquinas (hereda de Entidad, no se mueve y rebota con impulso)
  logica/               Reglas, sin dibujo ni teclado
    campo.h             Medidas de la cancha y las porterias
    fisica.*            Choques entre entidades, bandas, postes y deteccion de gol
    marcador.h          Goles de cada equipo
    apuntar.*           Convierte "arrastrar el mouse" en un impulso
    partida.*           Turnos, fases, autogoles, limite de 50 jugadas
  control/              Quien decide los tiros
    controlador.*       Clase base abstracta
    c_humano.*          Jugador con mouse
  vista/                Todo lo que se dibuja
    partido.*           Cancha, fichas, flechas, marcador, letreros de inicio y gol
    botones.*           Colores y botones
    texto.*             Texto centrado; usa la fuente de raylib si a la tuya le falta una letra
    fuentes.*           Carga titulo.ttf y texto.ttf
    recursos.*          Carga los PNG (RAII)
    pixelado.*          Filtro pixelado que solo afecta imagenes
    fondo_juego.*       Foto de fondo del partido y papel picado
    fondo_menu.*        Foto o video de fondo de los menus
  estados/              Cada pantalla (todas heredan de Estado)
    e_menu.*            Portada
    e_seleccion.*       Nombres de los equipos
    e_configuracion.*   Pantalla completa y pixelado
    e_instrucciones.*   Como se juega
    e_juego.*           El partido y la pausa
    e_fin.*             Ganador o empate, revancha
    menu_vertical.*     Columna de botones que usan todos los menus
```

## 2. Como fluye un frame

1. `Juego::Ejecutar()` llama a `Actualizar()` de la pantalla actual.
2. En el partido, `EstadoJuego::Actualizar()` le pide a cada `Controlador` que `Pensar()`.
   Cada jugador lee el mouse y llama a `partida.PlanearTiro()` y `partida.TerminarTurno()`.
3. `Partida::Actualizar()` mueve todo con la fisica y revisa goles.
4. `EstadoJuego` convierte los eventos de la partida (golpes, goles) en sonidos.
5. `Juego` llama a `Dibujar()` de la pantalla, que usa las funciones de `vista/`.

## 3. Los 4 pilares de POO, con ejemplos para mostrar

**Abstraccion.** Hay tres clases base abstractas (con metodos `= 0`):
- `Entidad`: `ColorBase()` y `NombreSprite()`.
- `Estado`: `Actualizar()` y `Dibujar()`.
- `Controlador`: `Pensar()` y `Nombre()`.

**Encapsulamiento.**
- `Entidad` tiene sus datos `protected`. La fisica no cambia la velocidad directamente: usa `Impulso()`, `Empujar()` y `Rebotar()`.
- `Marcador` solo deja `Anotar()` y `Reiniciar()`.
- `Partida::PlanearTiro()` rechaza el tiro si no es tu turno o la ficha no es tuya.
- La vista solo recibe referencias `const`: puede leer, no cambiar.

**Herencia.**
- `Ficha`, `Balon` y `Rebotador` heredan de `Entidad` y reutilizan su fisica y sus choques.
- Las 6 pantallas heredan de `Estado`.
- `ControladorHumano` hereda de `Controlador`. La base abstracta permite agregar otro tipo de jugador (por ejemplo un bot) sin tocar `EstadoJuego`.

**Polimorfismo.** Tres lugares para enseñar en el codigo:
1. `EstadoJuego::Dibujar()`: `for (const Entidad* entidad : partida.Entidades())` dibuja fichas y balon con el mismo codigo; cada uno responde `NombreSprite()` a su manera.
2. `EstadoJuego::Actualizar()`: llama `Pensar()` en dos `std::unique_ptr<Controlador>` sin saber que clase concreta hay detras.
3. `Actualizar()` es virtual y cada hija hace algo distinto: `Balon` llama al del padre y agrega la estela;
   `Rebotador` NO se mueve (solo baja su animacion de "inflado"). Los choques los trata igual que a cualquier entidad.

**Extras que suman puntos:**
- **Composicion:** `Partida` tiene un `Campo`, un `Marcador`, `Fichas`, un `Balon` y 4 `Rebotadores`. `EstadoJuego` tiene una `Partida` y dos `Controladores`.
- **Responsabilidad unica:** `Partida` no sabe de teclado, dibujo ni audio; solo "avisa" eventos.
- **RAII:** `Audio`, `Recursos` y `TexturaPixelable` cargan en el constructor y liberan en el destructor. Tienen la copia borrada.

## 4. Errores que corregimos del codigo original

- `Entidad::Colocar` hacia `pos = pos` (se asignaba a si misma y no movia nada).
- `Apuntar` solo disparaba si arrastrabas exactamente a la distancia maxima.
- En el menu, la `x` de los botones estaba mal calculada y el texto usaba el ancho en lugar del alto.
- El ENTER que terminaba el turno del jugador 1 tambien terminaba el del jugador 2.

## 5. Reparto sugerido para explicar

- **Persona A (logica):** `entidades/`, `logica/`, `control/`.
- **Persona B (interfaz):** `nucleo/`, `estados/`, `vista/`.
