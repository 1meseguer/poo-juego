#include "estados/menu_vertical.h"
#include "nucleo/audio.h"
#include "nucleo/pantalla.h"
#include "vista/botones.h"

namespace {
constexpr float ancho_boton = 440.0f;
constexpr float alto_boton = 60.0f;
constexpr float separacion = 18.0f;
}

MenuVertical::MenuVertical(int cantidad, float primer_y, bool usar_w_s)
    : cantidad(cantidad), primer_y(primer_y), usar_w_s(usar_w_s) {}   // en la pantalla de nombres va en false porque w y s son letras

Rectangle MenuVertical::Boton(int indice) const {
    return {(pantalla::ancho - ancho_boton) / 2.0f, primer_y + indice * (alto_boton + separacion), ancho_boton, alto_boton};
}

int MenuVertical::DireccionHorizontal() const {
    if (IsKeyPressed(KEY_RIGHT) || (usar_w_s && IsKeyPressed(KEY_D))) return 1;
    if (IsKeyPressed(KEY_LEFT) || (usar_w_s && IsKeyPressed(KEY_A))) return -1;
    return 0;
}

int MenuVertical::Actualizar(Audio& audio) {
    if (IsKeyPressed(KEY_DOWN) || (usar_w_s && IsKeyPressed(KEY_S))) {
        seleccion = (seleccion + 1) % cantidad;
        audio.Reproducir(Audio::Efecto::Click);
    }
    if (IsKeyPressed(KEY_UP) || (usar_w_s && IsKeyPressed(KEY_W))) {
        seleccion = (seleccion - 1 + cantidad) % cantidad;
        audio.Reproducir(Audio::Efecto::Click);
    }

    int activado = -1;
    for (int indice = 0; indice < cantidad; ++indice) {
        if (!CheckCollisionPointRec(GetMousePosition(), Boton(indice))) continue;
        const Vector2 movimiento = GetMouseDelta();
        if (movimiento.x != 0.0f || movimiento.y != 0.0f) seleccion = indice;   // solo si el mouse se movio, si no le gana al teclado
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) { seleccion = indice; activado = indice; }
    }
    if (IsKeyPressed(KEY_ENTER) || (usar_w_s && IsKeyPressed(KEY_SPACE))) activado = seleccion;
    if (activado >= 0) audio.Reproducir(Audio::Efecto::Click);
    return activado;
}

void MenuVertical::Dibujar(const std::vector<std::string>& textos) const {
    for (int indice = 0; indice < cantidad; ++indice)
        vista::DibujarBoton(Boton(indice), textos[indice].c_str(), indice == seleccion);
}
