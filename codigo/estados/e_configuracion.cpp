#include "estados/e_configuracion.h"
#include "estados/e_instrucciones.h"
#include "estados/e_menu.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "vista/botones.h"
#include "vista/pixelado.h"
#include "vista/texto.h"

namespace {
enum Boton { Controles, PantallaCompleta, Pixelado, Volver, CantidadBotones };
}

EstadoConfiguracion::EstadoConfiguracion(Juego& juego) : Estado(juego), botones(CantidadBotones, 230.0f) {
    juego.GetAudio().TocarMusicaDeMenu();
}

void EstadoConfiguracion::Actualizar(float delta_tiempo) {
    tiempo += delta_tiempo;
    fondo.Actualizar(delta_tiempo);
    if (IsKeyPressed(KEY_ESCAPE)) { juego.CambiarEstado<EstadoMenu>(); return; }

    const int activado = botones.Actualizar(juego.GetAudio());
    const int direccion = botones.DireccionHorizontal();   // Izquierda/derecha cambian el valor
    const int seleccion = botones.Seleccion();

    if (activado == Controles) juego.CambiarEstado<EstadoInstrucciones>(true);
    if (activado == PantallaCompleta || (seleccion == PantallaCompleta && direccion != 0)) juego.AlternarPantallaCompleta();
    if (activado == Pixelado) juego.CambiarPixelado(1);
    if (seleccion == Pixelado && direccion != 0) juego.CambiarPixelado(direccion);
    if (activado == Volver) juego.CambiarEstado<EstadoMenu>();
}

void EstadoConfiguracion::Dibujar() {
    DibujarFondoDeMenu(fondo, tiempo);
    vista::TextoConSombra("CONFIGURACION", pantalla::ancho / 2.0f, 100, 56, vista::amarillo);

    botones.Dibujar({"CONTROLES",
                     juego.PantallaCompleta() ? "PANTALLA COMPLETA   SI" : "PANTALLA COMPLETA   NO",
                     TextFormat("PIXELADO   %s", pixelado::Nombre(juego.NivelPixelado())),
                     "VOLVER"});
    vista::DibujarFlechasLaterales(botones.Boton(PantallaCompleta), botones.Seleccion() == PantallaCompleta);
    vista::DibujarFlechasLaterales(botones.Boton(Pixelado), botones.Seleccion() == Pixelado);
}
