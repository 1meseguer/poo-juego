#include "estados/e_juego.h"
#include "estados/e_fin.h"
#include "estados/e_menu.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "control/c_humano.h"
#include "logica/apuntar.h"
#include "vista/botones.h"
#include "vista/fondo_juego.h"
#include "vista/partido.h"
#include "vista/texto.h"
#include "raymath.h"
#include <cmath>
#include <initializer_list>

namespace {
constexpr float cambio_de_volumen = 0.1f;
}

EstadoJuego::EstadoJuego(Juego& juego, std::string nombre_rojo, std::string nombre_azul)
    : Estado(juego), menu_pausa(CantidadOpciones, 250.0f) {
    controladores[0] = std::make_unique<ControladorHumano>(0, nombre_rojo);
    controladores[1] = std::make_unique<ControladorHumano>(1, nombre_azul);
    juego.GetAudio().TocarMusicaDePartido();
}

void EstadoJuego::Actualizar(float delta_tiempo) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        en_pausa = !en_pausa;
        menu_pausa.Seleccionar(Continuar);
        juego.GetAudio().Reproducir(Audio::Efecto::Click);
        return;
    }
    if (en_pausa) { ActualizarPausa(); return; }

    tiempo += delta_tiempo;
    delta_tiempo = std::fmin(delta_tiempo, 0.05f);   // Si la ventana se congela, que la fisica no "salte"

    // Antes de cada turno se avisa para que el rival no vea los tiros
    if (partida.GetFase() == Partida::Fase::Planeando && turno_ya_avisado != partida.NumeroTurno()) {
        turno_ya_avisado = partida.NumeroTurno();
        if (!ya_vio_pantalla_completa[partida.Turno()]) tapando_pantalla = true;   // Primera vez: pantalla con boton
        else tiempo_letrero_turno = duracion_letrero_turno;                         // Despues: letrero de 3 segundos
    }
    if (tapando_pantalla) {
        const bool click_en_listo = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), BotonListo());
        if (IsKeyPressed(KEY_ENTER) || click_en_listo) {
            tapando_pantalla = false;
            ya_vio_pantalla_completa[partida.Turno()] = true;
            juego.GetAudio().Reproducir(Audio::Efecto::Click);
        }
        return;   // El reloj del turno no corre mientras esta tapada
    }
    if (tiempo_letrero_turno > 0.0f) {
        tiempo_letrero_turno -= delta_tiempo;
        return;   // Tampoco corre mientras se ve el letrero
    }

    // Polimorfismo: se le pregunta a cada Controlador sin saber que clase concreta es.
    // Primero el que NO tiene el turno (solo limpia su flecha) y despues el que lo tiene.
    // Asi el ENTER que termina el turno del jugador 1 no termina tambien el del jugador 2.
    const int turno = partida.Turno();
    controladores[1 - turno]->Pensar(partida, delta_tiempo);
    controladores[turno]->Pensar(partida, delta_tiempo);
    partida.Actualizar(delta_tiempo);
    ReproducirSonidos();

    if (partida.GetFase() == Partida::Fase::Fin) {
        const Marcador& marcador = partida.GetMarcador();
        juego.CambiarEstado<EstadoFin>(partida.Ganador(), marcador.Goles(0), marcador.Goles(1),
                                       controladores[0]->Nombre(), controladores[1]->Nombre());
    }
}

void EstadoJuego::ReproducirSonidos() {
    Audio& audio = juego.GetAudio();
    for (const Partida::Evento& evento : partida.TomarEventos()) {
        switch (evento.tipo) {
            case Partida::TipoEvento::Golpe:
                if (evento.intensidad > 30.0f) audio.Reproducir(Audio::Efecto::Golpe, Clamp(evento.intensidad / 600.0f, 0.2f, 1.0f));
                break;
            case Partida::TipoEvento::Rebote:
                if (evento.intensidad > 60.0f) audio.Reproducir(Audio::Efecto::Rebote, Clamp(evento.intensidad / 700.0f, 0.15f, 1.0f));
                break;
            case Partida::TipoEvento::Lanzamiento:
                audio.Reproducir(Audio::Efecto::Lanzar, Clamp(evento.intensidad / Apuntar::impulso_maximo, 0.3f, 1.0f));
                break;
            case Partida::TipoEvento::Gol:
                audio.Reproducir(Audio::Efecto::Gol);
                break;
            default:
                break;
        }
    }
}

void EstadoJuego::ActualizarPausa() {
    Audio& audio = juego.GetAudio();
    const int opcion_activada = menu_pausa.Actualizar(audio);

    // Izquierda / derecha cambian el volumen de la barra seleccionada
    const float cambio = menu_pausa.DireccionHorizontal() * cambio_de_volumen;
    if (cambio != 0.0f && menu_pausa.Seleccion() == VolumenMusica) audio.CambiarVolumenMusica(cambio);
    if (cambio != 0.0f && menu_pausa.Seleccion() == VolumenEfectos) audio.CambiarVolumenEfectos(cambio);

    if (opcion_activada == Continuar) en_pausa = false;
    if (opcion_activada == IrAlMenu) juego.CambiarEstado<EstadoMenu>();
}

void EstadoJuego::Dibujar() {
    FondoJuego::Dibujar(tiempo);
    vista::DibujarCampo(partida.GetCampo(), recursos);

    const Controlador& en_turno = *controladores[partida.Turno()];
    vista::DibujarResaltado(partida, en_turno.GetPunteria(), tiempo);
    vista::DibujarEstela(partida.GetBalon());
    vista::DibujarTirosPlaneados(partida);

    // Un solo ciclo sobre punteros a Entidad: fichas y balon por igual
    for (const Entidad* entidad : partida.Entidades()) vista::DibujarEntidad(*entidad, recursos);

    vista::DibujarPunteria(partida, en_turno.GetPunteria());
    vista::DibujarMarcador(partida, *controladores[0], *controladores[1]);
    vista::DibujarLetreroGol(partida, *controladores[0], *controladores[1]);
    vista::DibujarLetreroInicio(partida);
    const bool esperando_aviso = tapando_pantalla || tiempo_letrero_turno > 0.0f;
    if (partida.GetFase() == Partida::Fase::Planeando && !esperando_aviso)
        vista::DibujarBotonTerminarTurno(vista::ColorEquipo(partida.Turno()));
    if (tiempo_letrero_turno > 0.0f) {
        const int equipo = partida.Turno();
        vista::DibujarLetreroTurno(1.0f - tiempo_letrero_turno / duracion_letrero_turno, equipo,
                                   controladores[equipo]->Nombre(), controladores[1 - equipo]->Nombre());
    }

    if (tapando_pantalla) DibujarPantallaTapada();   // Al final, para que tape todo
    if (en_pausa) DibujarPausa();
}

Rectangle EstadoJuego::BotonListo() {
    return {pantalla::ancho / 2.0f - 170.0f, 470.0f, 340.0f, 64.0f};
}

void EstadoJuego::DibujarPantallaTapada() const {
    const float centro_x = pantalla::ancho / 2.0f;
    const int equipo = partida.Turno();
    DrawRectangle(0, 0, pantalla::ancho, pantalla::alto, Color{10, 10, 20, 250});   // Casi opaco: no se ve la cancha
    vista::TextoConSombra(TextFormat("TURNO DE %s", controladores[equipo]->Nombre()), centro_x, 200, 56, vista::ColorEquipo(equipo));
    vista::TextoCentrado(TextFormat("%s, VOLTEA O TAPATE LOS OJOS", controladores[1 - equipo]->Nombre()), centro_x, 300, 30, RAYWHITE);
    vista::TextoCentrado("CUANDO ESTEN LISTOS, PRESIONA EL BOTON O ENTER", centro_x, 350, 22, Fade(RAYWHITE, 0.7f));
    vista::DibujarBoton(BotonListo(), "ESTOY LISTO", CheckCollisionPointRec(GetMousePosition(), BotonListo()));
}

void EstadoJuego::DibujarPausa() const {
    const float centro_x = pantalla::ancho / 2.0f;
    const Audio& audio = juego.GetAudio();
    DrawRectangle(0, 0, pantalla::ancho, pantalla::alto, Color{0, 0, 0, 170});
    DrawRectangleRounded({centro_x - 270, 140, 540, 450}, 0.08f, 8, Color{25, 25, 40, 240});
    vista::TextoConSombra("PAUSA", centro_x, 165, 56, vista::amarillo);

    menu_pausa.Dibujar({"CONTINUAR", "", "", "IR AL MENU"});

    // Las dos opciones de volumen: nombre a la izquierda y barra de 10 cuadritos a la derecha
    for (int opcion : {VolumenMusica, VolumenEfectos}) {
        const Rectangle boton = menu_pausa.Boton(opcion);
        const bool seleccionada = menu_pausa.Seleccion() == opcion;
        const Color color_texto = seleccionada ? vista::cafe_oscuro : RAYWHITE;
        const float volumen = (opcion == VolumenMusica) ? audio.VolumenMusica() : audio.VolumenEfectos();
        const int cuadritos_llenos = static_cast<int>(volumen * 10.0f + 0.5f);

        vista::TextoCentrado(opcion == VolumenMusica ? "MUSICA" : "EFECTOS", boton.x + 80, boton.y + 18, 24, color_texto);
        for (int cuadrito = 0; cuadrito < 10; ++cuadrito) {
            const Color color_lleno = seleccionada ? vista::rojo_equipo : vista::amarillo;
            DrawRectangleRec({boton.x + 165 + cuadrito * 21.0f, boton.y + 16, 17, 28}, cuadrito < cuadritos_llenos ? color_lleno : Fade(color_texto, 0.2f));
        }
        vista::TextoCentrado(TextFormat("%d%%", cuadritos_llenos * 10), boton.x + boton.width - 40, boton.y + 20, 20, color_texto);
    }
}
