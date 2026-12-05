#ifndef FICHA_H
#define FICHA_H

#include "entidades/entidad.h"

class Ficha : public Entidad {
public:
    Ficha(Vector2 pos, int equipo);

    Color ColorBase() const override;
    int Equipo() const { return equipo; }

private:
    int equipo;  // 0 = rojo, 1 = azul
};

#endif