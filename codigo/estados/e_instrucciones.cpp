#include "estados/e_instrucciones.h"
#include "estados/e_configuracion.h"
#include "estados/e_menu.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "vista/botones.h"
#include "vista/texto.h"

namespace {
Rectangle BotonVolver() { return {pantalla::ancho / 2.0f - 150.0f, 630.0f, 300.0f, 56.0f}; }

struct Linea {
    const char* texto;
    bool es_titulo;
};

const Linea lineas[] = {
    {"OBJETIVO", true},
    {"Mete el balon en la porteria rival. Gana el primero que anote 3 goles.", false},
    {"TU TURNO", true},
    {"Haz click en uno de tus totopos y arrastra. La punta de la flecha marca a donde va y que tan fuerte.", false},
    {"Puedes planear 0, 1, 2 o los 3 totopos. Para cambiar un tiro, vuelve a arrastrar ese totopo.", false},
    {"Termina con ENTER o con el boton TERMINAR TURNO. Tienes 25 segundos.", false},
    {"MOVIMIENTO", true},
    {"Cuando los dos equipos ya planearon, TODOS los totopos se mueven al mismo tiempo.", false},
    {"Los hongos de las esquinas rebotan con fuerza: usalos para hacer tiros de banda.", false},
    {"Despues de 50 jugadas gana quien lleve mas goles, o queda empate.", false},
    {"1 CONTRA 1", true},
    {"Antes de cada turno se avisa para que el rival se voltee o se tape los ojos (la primera vez con un boton).", false},
    {"ESC durante el partido abre la pausa. F11 pantalla completa. F2 pixelado.", false},
};
}

EstadoInstrucciones::EstadoInstrucciones(Juego& juego, bool volver_a_configuracion)
    : Estado(juego), volver_a_configuracion(volver_a_configuracion) {
    juego.GetAudio().TocarMusicaDeMenu();
}

void EstadoInstrucciones::Actualizar(float delta_tiempo) {
    tiempo += delta_tiempo;
    fondo.Actualizar(delta_tiempo);
    const bool click_en_volver = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), BotonVolver());
    if (!IsKeyPressed(KEY_ESCAPE) && !IsKeyPressed(KEY_ENTER) && !click_en_volver) return;

    juego.GetAudio().Reproducir(Audio::Efecto::Click);
    if (volver_a_configuracion) juego.CambiarEstado<EstadoConfiguracion>();
    else juego.CambiarEstado<EstadoMenu>();
}

void EstadoInstrucciones::Dibujar() {
    const float centro_x = pantalla::ancho / 2.0f;
    DibujarFondoDeMenu(fondo, tiempo);
    DrawRectangleRounded({centro_x - 520, 40, 1040, 570}, 0.06f, 8, Color{0, 0, 0, 170});
    vista::TextoConSombra("INSTRUCCIONES", centro_x, 55, 52, vista::amarillo);

    float y = 125;
    for (const Linea& linea : lineas) {
        if (linea.es_titulo) {
            y += 6;
            vista::TextoCentrado(linea.texto, centro_x, y, 24, vista::amarillo);
            y += 32;
        } else {
            vista::TextoAjustado(linea.texto, centro_x, y + 10, 20, 980, RAYWHITE);
            y += 29;
        }
    }
    vista::DibujarBoton(BotonVolver(), "VOLVER", CheckCollisionPointRec(GetMousePosition(), BotonVolver()));
}
