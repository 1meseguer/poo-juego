#include "estados/e_menu.h"
#include "estados/e_configuracion.h"
#include "estados/e_instrucciones.h"
#include "estados/e_seleccion.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "vista/botones.h"
#include "vista/fondo_juego.h"
#include "vista/fuentes.h"
#include "vista/texto.h"
#include <cmath>

namespace {
enum Boton { Jugar, Instrucciones, Configuracion, Salir, CantidadBotones };
}

void DibujarFondoDeMenu(const FondoMenu& fondo, float tiempo) {
    if (!fondo.Dibujar()) FondoJuego::Dibujar(tiempo, false);   // si no hay fondo_menu usa el del juego sin banderines
}

EstadoMenu::EstadoMenu(Juego& juego) : Estado(juego), botones(CantidadBotones, 330.0f) {   // el constructor ya prende la musica de menu, si ya sonaba no la reinicia
    juego.GetAudio().TocarMusicaDeMenu();
}

void EstadoMenu::Actualizar(float delta_tiempo) {
    tiempo += delta_tiempo;
    fondo.Actualizar(delta_tiempo);
    switch (botones.Actualizar(juego.GetAudio())) {
        case Jugar: juego.CambiarEstado<EstadoSeleccion>(); break;   // se cambia hasta el siguiente frame, no truena aunque se borre este menu
        case Instrucciones: juego.CambiarEstado<EstadoInstrucciones>(false); break;
        case Configuracion: juego.CambiarEstado<EstadoConfiguracion>(); break;
        case Salir: juego.Salir(); break;
        default: break;
    }
}

void EstadoMenu::DibujarLogo() const {
    const float centro_x = pantalla::ancho / 2.0f, centro_y = 180.0f;
    const float latido = 1.0f + 0.02f * std::sin(tiempo * 3.0f);   // crece y se encoge poquito con el seno
    const Texture2D* logo = recursos.Textura("logo");
    if (logo == nullptr) {   // sin logo.png escribe el titulo con la fuente
        const int tamano = static_cast<int>(84 * latido);
        vista::TextoCentradoConFuente(Fuentes::Titulo(), "TOTOPO STRIKE!", centro_x + 5, centro_y - tamano / 2.0f + 5, tamano, Color{120, 20, 20, 255});
        vista::TextoCentradoConFuente(Fuentes::Titulo(), "TOTOPO STRIKE!", centro_x, centro_y - tamano / 2.0f, tamano, vista::amarillo);
        return;
    }
    const float escala = std::fmin(760.0f / logo->width, 220.0f / logo->height) * latido;
    const float ancho = logo->width * escala, alto = logo->height * escala;
    DrawTexturePro(*logo, {0, 0, (float)logo->width, (float)logo->height}, {centro_x, centro_y, ancho, alto}, {ancho / 2, alto / 2}, 0.0f, WHITE);
}

void EstadoMenu::Dibujar() {
    const float centro_x = pantalla::ancho / 2.0f;
    DibujarFondoDeMenu(fondo, tiempo);

    for (int lado = 0; lado < 2; ++lado) {
        const Texture2D* imagen = recursos.Textura(lado == 0 ? "totopo_rojo" : "totopo_azul");
        if (imagen == nullptr) continue;
        const float tamano = 150.0f;
        const float x = centro_x + (lado == 0 ? -520.0f : 520.0f);
        const float y = 180 + std::sin(tiempo * 2.0f + lado * 3.0f) * 14.0f;
        DrawTexturePro(*imagen, {0, 0, (float)imagen->width, (float)imagen->height}, {x, y, tamano, tamano},
                       {tamano / 2, tamano / 2}, std::sin(tiempo * 1.5f + lado) * 12.0f, WHITE);
    }

    DibujarLogo();
    botones.Dibujar({"JUGAR", "INSTRUCCIONES", "CONFIGURACION", "SALIR"});
}
