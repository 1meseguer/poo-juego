#ifndef FICHA_H
#define FICHA_H

#include "entidades/entidad.h"

// Un totopo jugador. Hereda toda la fisica de Entidad.
class Ficha : public Entidad {
public:
    static constexpr float radio_ficha = 28.0f;

    Ficha(Vector2 posicion, int equipo);

    Color ColorBase() const override { return (equipo == 0) ? RED : BLUE; }
    const char* NombreSprite() const override { return (equipo == 0) ? "totopo_rojo" : "totopo_azul"; }
    int Equipo() const { return equipo; }

private:
    int equipo;   // 0 = rojo, 1 = azul
};

#endif
