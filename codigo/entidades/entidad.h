#ifndef ENTIDAD_H
#define ENTIDAD_H

#include "raylib.h"

class Entidad {
public:
    Entidad(Vector2 pos, float radio, float masa, float fricc); // Posicion, Radio, Masa, Friccion
    virtual ~Entidad() = default;

    void Mover(float dt);
    void Impulso(Vector2 impulso);
    void Colocar(Vector2 pos);

    virtual Color ColorBase() const = 0;

    Vector2 Pos() const { return pos; }
    Vector2 Vel() const { return vel; }
    float Radio() const { return radio; }
    bool Quieto() const { return vel.x == 0.0f && vel.y == 0.0f; } 

protected:
    Vector2 pos;
    Vector2 vel{0.0f, 0.0f};
    float radio;
    float masa;
    float fricc;
};

#endif