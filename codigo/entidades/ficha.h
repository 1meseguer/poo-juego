#ifndef FICHA_H
#define FICHA_H

#include "entidades/entidad.h"

// hereda de entidad, ya trae toda la fisica, aqui solo va el equipo
class Ficha : public Entidad {
public:
    static constexpr float radio_ficha = 28.0f;

    Ficha(Vector2 posicion, int equipo);

    Color ColorBase() const override { return (equipo == 0) ? RED : BLUE; }   // override de las virtuales, por eso el dibujo no pregunta que tipo es
    const char* NombreSprite() const override { return (equipo == 0) ? "totopo_rojo" : "totopo_azul"; }
    int Equipo() const { return equipo; }

private:
    int equipo;
};

#endif
