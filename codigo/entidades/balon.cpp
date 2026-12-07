#include "entidades/balon.h"

Balon::Balon(Vector2 posicion) : Entidad(posicion, radio_balon, 0.45f, 1.1f) {
    for (Vector2& punto : estela) punto = posicion;
}

void Balon::Actualizar(float delta_tiempo) {
    Entidad::Actualizar(delta_tiempo);   // Reutiliza la fisica del padre

    // Guardar una posicion nueva en la estela cada ~16 ms
    tiempo_desde_estela += delta_tiempo;
    if (tiempo_desde_estela >= 0.016f) {
        tiempo_desde_estela = 0.0f;
        for (int indice = largo_estela - 1; indice > 0; --indice) estela[indice] = estela[indice - 1];
        estela[0] = posicion;
    }
    if (Quieto()) for (Vector2& punto : estela) punto = posicion;
}
