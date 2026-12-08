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
    : Estado(juego), menu_pausa(CantidadOpciones, 250.0f) {   // el constructor arma los dos controladores humanos y cambia a la musica de partido
    controladores[0] = std::make_unique<ControladorHumano>(0, nombre_rojo);
    controladores[1] = std::make_unique<ControladorHumano>(1, nombre_azul);
    juego.GetAudio().TocarMusicaDePartido();
}

void EstadoJuego::Actualizar(float delta_tiempo) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        en_pausa = !en_pausa;   // esc prende y apaga la pausa y ese frame ya no hace nada mas
        menu_pausa.Seleccionar(Continuar);
        juego.GetAudio().Reproducir(Audio::Efecto::Click);
        return;
    }
    if (en_pausa) { ActualizarPausa(); return; }

    tiempo += delta_tiempo;
    delta_tiempo = std::fmin(delta_tiempo, 0.05f);   // tope al dt, si la ventana se trabo no quiero que todo salte de golpe

    if (partida.GetFase() == Partida::Fase::Planeando && turno_ya_avisado != partida.NumeroTurno()) {   // turno nuevo, toca tapar la pantalla o poner el letrero
        turno_ya_avisado = partida.NumeroTurno();
        if (!ya_vio_pantalla_completa[partida.Turno()]) tapando_pantalla = true;
        else tiempo_letrero_turno = duracion_letrero_turno;
    }
    if (tapando_pantalla) {
        const bool click_en_listo = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), BotonListo());
        if (IsKeyPressed(KEY_ENTER) || click_en_listo) {
            tapando_pantalla = false;
            ya_vio_pantalla_completa[partida.Turno()] = true;
            juego.GetAudio().Reproducir(Audio::Efecto::Click);
        }
        return;
    }
    if (tiempo_letrero_turno > 0.0f) {
        tiempo_letrero_turno -= delta_tiempo;   // mientras sale el letrero la partida queda congelada
        return;
    }

    const int turno = partida.Turno();
    controladores[1 - turno]->Pensar(partida);   // primero el que no tiene turno, si no el mismo enter terminaba los dos turnos
    controladores[turno]->Pensar(partida);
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
    for (const Partida::Evento& evento : partida.TomarEventos()) {   // aqui se traducen los eventos de la partida a sonidos
        switch (evento.tipo) {
            case Partida::TipoEvento::Golpe:
                if (evento.intensidad > 30.0f) audio.Reproducir(Audio::Efecto::Golpe, Clamp(evento.intensidad / 600.0f, 0.2f, 1.0f));   // golpes muy suaves no suenan, el volumen sube con la fuerza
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

    for (const Entidad* entidad : partida.Entidades()) vista::DibujarEntidad(*entidad, recursos);   // un solo for para todo, cada entidad dice su sprite por las virtuales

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

    if (tapando_pantalla) DibujarPantallaTapada();   // al final para que tape todo lo de abajo
    if (en_pausa) DibujarPausa();
}

Rectangle EstadoJuego::BotonListo() {
    return {pantalla::ancho / 2.0f - 170.0f, 470.0f, 340.0f, 64.0f};
}

void EstadoJuego::DibujarPantallaTapada() const {
    const float centro_x = pantalla::ancho / 2.0f;
    const int equipo = partida.Turno();
    DrawRectangle(0, 0, pantalla::ancho, pantalla::alto, Color{10, 10, 20, 250});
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

    menu_pausa.Dibujar({"CONTINUAR", "", "", "IR AL MENU"});   // los de volumen van vacios porque abajo se les pinta la barra

    for (int opcion : {VolumenMusica, VolumenEfectos}) {
        const Rectangle boton = menu_pausa.Boton(opcion);
        const bool seleccionada = menu_pausa.Seleccion() == opcion;
        const Color color_texto = seleccionada ? vista::cafe_oscuro : RAYWHITE;
        const float volumen = (opcion == VolumenMusica) ? audio.VolumenMusica() : audio.VolumenEfectos();
        const int cuadritos_llenos = static_cast<int>(volumen * 10.0f + 0.5f);   // volumen de 0 a 1 a 10 cuadritos, redondeado

        vista::TextoCentrado(opcion == VolumenMusica ? "MUSICA" : "EFECTOS", boton.x + 80, boton.y + 18, 24, color_texto);
        for (int cuadrito = 0; cuadrito < 10; ++cuadrito) {
            const Color color_lleno = seleccionada ? vista::rojo_equipo : vista::amarillo;
            DrawRectangleRec({boton.x + 165 + cuadrito * 21.0f, boton.y + 16, 17, 28}, cuadrito < cuadritos_llenos ? color_lleno : Fade(color_texto, 0.2f));
        }
        vista::TextoCentrado(TextFormat("%d%%", cuadritos_llenos * 10), boton.x + boton.width - 40, boton.y + 20, 20, color_texto);
    }
}
