#include "entidades/balon.h"

// masa 0.45
Balon::Balon(Vector2 posicion) : Entidad(posicion, radio_balon, 0.45f, 1.1f) {
    for (Vector2& punto : estela) punto = posicion;
}

void Balon::Actualizar(float delta_tiempo) {
    Entidad::Actualizar(delta_tiempo);   

    tiempo_desde_estela += delta_tiempo;
    if (tiempo_desde_estela >= 0.016f) {   
        tiempo_desde_estela = 0.0f;
        for (int indice = largo_estela - 1; indice > 0; --indice) estela[indice] = estela[indice - 1];
        estela[0] = posicion;
    }
    if (Quieto()) for (Vector2& punto : estela) punto = posicion;   
}
