#ifndef APUNTAR_H
#define APUNTAR_H

#include <optional>
#include "raylib.h"
#include "entidades/entidad.h"

// Convierte un gesto de arrastrar en un impulso. No dibuja ni lee input.
class Apuntar {
public:
    // Devuelve el impulso solo en el frame en que se suelta un tiro válido.
    std::optional<Vector2> Actualizar(const Entidad& obj, Vector2 mouse, bool presionado, bool soltado);

    bool Activo() const { return arrastrar; }
    Vector2 Direccion() const { return direccion; }
    float Potencia() const { return potencia; } // 0 a 1

private:
    bool arrastrar = false;
    Vector2 direccion{0.0f, 0.0f};
    float potencia = 0.0f;
};

#endif