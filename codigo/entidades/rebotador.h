#ifndef REBOTADOR_H
#define REBOTADOR_H

#include "entidades/entidad.h"

// Hongo fijo de las esquinas: no se mueve y hace rebotar con impulso extra.
// Hereda de Entidad para usar los mismos choques y el mismo dibujo que fichas y balon.
class Rebotador : public Entidad {
public:
    static constexpr float radio_rebotador = 40.0f;
    static constexpr float restitucion = 1.3f;   // Mas de 1: sale mas rapido de lo que llego

    explicit Rebotador(Vector2 posicion);

    void Actualizar(float delta_tiempo) override;   // Polimorfismo: no se mueve, solo baja el "inflado"
    Color ColorBase() const override { return Color{230, 90, 120, 255}; }
    const char* NombreSprite() const override { return "rebotador"; }
    float EscalaDeDibujo() const override { return 1.0f + 0.25f * inflado; }

    void Golpear() { inflado = 1.0f; }   // Se infla un instante cuando algo le pega

private:
    float inflado = 0.0f;   // De 1 (recien golpeado) a 0
};

#endif
