#ifndef BALON_H
#define BALON_H

#include "entidades/entidad.h"

// El balon: mas ligero y con menos friccion que una ficha, y deja estela.
class Balon : public Entidad {
public:
    static constexpr float radio_balon = 16.0f;
    static constexpr int largo_estela = 10;

    explicit Balon(Vector2 posicion);

    void Actualizar(float delta_tiempo) override;   // Polimorfismo: fisica del padre + estela
    Color ColorBase() const override { return RAYWHITE; }
    const char* NombreSprite() const override { return "balon"; }

    const Vector2* Estela() const { return estela; }   // Ultimas posiciones, para dibujar

private:
    Vector2 estela[largo_estela]{};
    float tiempo_desde_estela = 0.0f;
};

#endif
