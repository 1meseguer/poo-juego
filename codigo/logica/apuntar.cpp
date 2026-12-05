#include "logica/apuntar.h"
#include "raymath.h"

namespace {
constexpr float arrastrar_max = 120.0f; // Distancia a la que se alcanza la potencia maxima
constexpr float arrastrar_min = 10.0f;  // Si es menor se cancela el tiro
constexpr float factor_impulso = 6.0f;  // Velocidad maxima de lanzamiento
}

std::optional<Vector2> Apuntar::Actualizar(const Entidad& obj, Vector2 mouse, bool presionado, bool soltado) {
    // Se puede arrastrar si se hace click sobre la entidad y esta quieto
    if (presionado && obj.Quieto() &&
        CheckCollisionPointCircle(mouse, obj.Pos(), obj.Radio())) {
        arrastrar = true;
    }
    if (!arrastrar) return std::nullopt;

    // obj.Pos() - mouse =  El tiro va a la direccion contraria al arrastre
    // mouse - Pos() = El tiro va a la direccion del mouse
    Vector2 v = Vector2Subtract(mouse, obj.Pos());
    float largo = Vector2Length(v);
    if (largo > arrastrar_max) {
        v = Vector2Scale(v, arrastrar_max / largo);
        largo = arrastrar_max;
    }
    direccion = v;
    potencia = largo / arrastrar_max;

    if (soltado) {
        arrastrar = false;
        if (largo >= arrastrar_max) return Vector2Scale(v, factor_impulso);
    }

    return std::nullopt;
}