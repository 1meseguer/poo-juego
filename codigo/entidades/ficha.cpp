#include "entidades/ficha.h"

Ficha::Ficha(Vector2 pos, int equipo) : Entidad(pos, 22.0f, 1.0f, 1.5f), equipo(equipo) {}

Color Ficha::ColorBase() const {
    return (equipo == 0) ? RED : BLUE;
}