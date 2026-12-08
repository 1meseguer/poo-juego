#include "entidades/ficha.h"

Ficha::Ficha(Vector2 posicion, int equipo)
    // primero arma la parte de entidad con su radio masa y friccion, luego el equipo
    : Entidad(posicion, radio_ficha, 1.0f, 1.6f), equipo(equipo) {
    giro = 0.35f;   // que el totopo gire poquito, si no marea
}
