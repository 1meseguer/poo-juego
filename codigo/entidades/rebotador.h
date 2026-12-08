#ifndef REBOTADOR_H
#define REBOTADOR_H

#include "entidades/entidad.h"

// hereda para poder chocar con la misma funcion que las fichas, pero nunca se mueve
class Rebotador : public Entidad {
public:
    static constexpr float radio_rebotador = 40.0f;
    static constexpr float restitucion = 1.3f;   // mas de 1 a proposito, regresa la cosa mas rapido de lo que llego

    explicit Rebotador(Vector2 posicion);

    void Actualizar(float delta_tiempo) override;
    Color ColorBase() const override { return Color{230, 90, 120, 255}; }
    const char* NombreSprite() const override { return "rebotador"; }
    float EscalaDeDibujo() const override { return 1.0f + 0.25f * inflado; }   // se infla cuando le pegan y se va desinflando

    void Golpear() { inflado = 1.0f; }

private:
    float inflado = 0.0f;
};

#endif
