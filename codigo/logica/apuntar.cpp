#include "logica/apuntar.h"
#include "raymath.h"

std::optional<Vector2> Apuntar::Actualizar(const Entidad& ficha, Vector2 mouse, bool presionado, bool soltado) {
    if (presionado && ficha.Quieto() && CheckCollisionPointCircle(mouse, ficha.Posicion(), ficha.Radio()))
        arrastrando = true;  
    if (!arrastrando) return std::nullopt;

  
    arrastre = Vector2Subtract(mouse, ficha.Posicion());
    float largo = Vector2Length(arrastre);
    if (largo > arrastre_maximo) {
        arrastre = Vector2Scale(arrastre, arrastre_maximo / largo);
        largo = arrastre_maximo;
    }
    potencia = largo / arrastre_maximo;

    if (!soltado) return std::nullopt;
    arrastrando = false;
    potencia = 0.0f;
    if (largo < arrastre_minimo) return std::nullopt;   // un click sin arrastrar no cuenta como tiro
    return Vector2Scale(arrastre, impulso_maximo / arrastre_maximo);  
}
