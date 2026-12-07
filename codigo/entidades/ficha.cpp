#include "entidades/ficha.h"

Ficha::Ficha(Vector2 posicion, int equipo)
    : Entidad(posicion, radio_ficha, 1.0f, 1.6f), equipo(equipo) {
    giro = 0.35f;   // Los totopos giran poquito al deslizarse
}
