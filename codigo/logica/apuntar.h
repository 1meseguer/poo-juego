#ifndef APUNTAR_H
#define APUNTAR_H

#include <optional>
#include "raylib.h"
#include "entidades/entidad.h"

// Convierte "arrastrar el mouse desde una ficha" en un impulso. No dibuja ni lee el mouse.
class Apuntar {
public:
    static constexpr float arrastre_maximo = 220.0f;   // A esta distancia se llega a la potencia maxima
    static constexpr float arrastre_minimo = 10.0f;    // Menos que esto cancela el tiro
    static constexpr float impulso_maximo = 960.0f;

    // Devuelve el impulso solo en el frame en que se suelta un tiro valido.
    std::optional<Vector2> Actualizar(const Entidad& ficha, Vector2 mouse, bool presionado, bool soltado);
    void Cancelar() { arrastrando = false; potencia = 0.0f; }

    bool Activo() const { return arrastrando; }
    Vector2 Arrastre() const { return arrastre; }   // Del centro de la ficha al mouse (con tope)
    float Potencia() const { return potencia; }     // De 0 a 1

private:
    bool arrastrando = false;
    Vector2 arrastre{0.0f, 0.0f};
    float potencia = 0.0f;
};

#endif
