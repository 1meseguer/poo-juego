#include "entidades/balon.h"

// masa 0.45
Balon::Balon(Vector2 posicion) : Entidad(posicion, radio_balon, 0.45f, 1.1f) {
    for (Vector2& punto : estela) punto = posicion;
}

void Balon::Actualizar(float delta_tiempo) {
    Entidad::Actualizar(delta_tiempo);   // reusa el mover de la base y luego lo suyo

    tiempo_desde_estela += delta_tiempo;
    if (tiempo_desde_estela >= 0.016f) {   // la estela se recorre por tiempo y no por frame, si no en 144hz se ve cortita
        tiempo_desde_estela = 0.0f;
        for (int indice = largo_estela - 1; indice > 0; --indice) estela[indice] = estela[indice - 1];
        estela[0] = posicion;
    }
    if (Quieto()) for (Vector2& punto : estela) punto = posicion;   // quieto la junto toda para que no quede la cola colgando
}
