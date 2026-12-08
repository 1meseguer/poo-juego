#ifndef APUNTAR_H
#define APUNTAR_H

#include <optional>
#include "raylib.h"
#include "entidades/entidad.h"

// arrastre del mouse, el humano tiene uno, no sabe nada de turnos
class Apuntar {
public:
    static constexpr float arrastre_maximo = 220.0f;
    static constexpr float arrastre_minimo = 10.0f;
    static constexpr float impulso_maximo = 960.0f;   // con esto se ajusta que tan fuerte pegan los tiros

    std::optional<Vector2> Actualizar(const Entidad& ficha, Vector2 mouse, bool presionado, bool soltado);
    void Cancelar() { arrastrando = false; potencia = 0.0f; }

    bool Activo() const { return arrastrando; }
    Vector2 Arrastre() const { return arrastre; }
    float Potencia() const { return potencia; }

private:
    bool arrastrando = false;
    Vector2 arrastre{0.0f, 0.0f};
    float potencia = 0.0f;
};

#endif
