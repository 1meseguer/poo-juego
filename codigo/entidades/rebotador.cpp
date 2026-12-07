#include "entidades/rebotador.h"

// Masa enorme: en los choques casi no se mueve y todo el rebote se lo lleva el otro
Rebotador::Rebotador(Vector2 posicion) : Entidad(posicion, radio_rebotador, 1000000.0f, 0.0f) {}

void Rebotador::Actualizar(float delta_tiempo) {
    Detener();   // Por si un choque le dio un poquito de velocidad
    inflado -= delta_tiempo * 5.0f;
    if (inflado < 0.0f) inflado = 0.0f;
}
