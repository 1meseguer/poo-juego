#include "entidades/entidad.h"
#include "raymath.h"
#include <cmath>

namespace {
constexpr float velocidad_minima = 5.0f;   // Mas lento que esto cuenta como detenido
}

Entidad::Entidad(Vector2 posicion, float radio, float masa, float friccion)
    : posicion(posicion), radio(radio), masa(masa), friccion(friccion) {}

void Entidad::Mover(float delta_tiempo) {
    posicion = Vector2Add(posicion, Vector2Scale(velocidad, delta_tiempo));

    // La imagen gira segun la distancia recorrida
    const float direccion_giro = (velocidad.x >= 0.0f) ? 1.0f : -1.0f;
    angulo += Vector2Length(velocidad) * delta_tiempo / radio * RAD2DEG * giro * direccion_giro;

    // Friccion: la velocidad baja de forma exponencial
    velocidad = Vector2Scale(velocidad, std::exp(-friccion * delta_tiempo));
    if (Vector2Length(velocidad) < velocidad_minima) Detener();
}

void Entidad::Impulso(Vector2 impulso) {
    velocidad = Vector2Add(velocidad, Vector2Scale(impulso, 1.0f / masa));
}

void Entidad::Colocar(Vector2 nueva_posicion) {
    posicion = nueva_posicion;
    Detener();
}

void Entidad::Empujar(Vector2 desplazamiento) {
    posicion = Vector2Add(posicion, desplazamiento);
}

float Entidad::Rebotar(Vector2 normal, float restitucion) {
    const float velocidad_hacia_pared = Vector2DotProduct(velocidad, normal);
    if (velocidad_hacia_pared >= 0.0f) return 0.0f;   // Ya se esta alejando
    velocidad = Vector2Subtract(velocidad, Vector2Scale(normal, (1.0f + restitucion) * velocidad_hacia_pared));
    return -velocidad_hacia_pared;
}
