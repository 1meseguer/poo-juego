#include "entidades/rebotador.h"

Rebotador::Rebotador(Vector2 posicion) : Entidad(posicion, radio_rebotador, 1000000.0f, 0.0f) {}   // masa gigante y cero friccion

void Rebotador::Actualizar(float delta_tiempo) {
    Detener();   // se resetea cada frame por si un choque le paso tantita velocidad
    inflado -= delta_tiempo * 5.0f; 
    if (inflado < 0.0f) inflado = 0.0f;
}
