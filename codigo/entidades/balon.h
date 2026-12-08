#ifndef BALON_H
#define BALON_H

#include "entidades/entidad.h"

// mas ligero que la ficha, mismo codigo de fisica por herencia
class Balon : public Entidad {
public:
    static constexpr float radio_balon = 16.0f;
    static constexpr int largo_estela = 10;

    explicit Balon(Vector2 posicion);

    void Actualizar(float delta_tiempo) override;   // se mueve igual que todos y aparte actualiza la estela
    Color ColorBase() const override { return RAYWHITE; }
    const char* NombreSprite() const override { return "balon"; }

    const Vector2* Estela() const { return estela; }

private:
    Vector2 estela[largo_estela]{};
    float tiempo_desde_estela = 0.0f;
};

#endif
