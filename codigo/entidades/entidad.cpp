#include "entidades/entidad.h"
#include "raymath.h"
#include <cmath>

namespace {
constexpr float velocidad_minima = 5.0f;   // abajo de esto lo paro, si no se queda temblando para siempre
}

Entidad::Entidad(Vector2 posicion, float radio, float masa, float friccion)
    : posicion(posicion), radio(radio), masa(masa), friccion(friccion) {}

void Entidad::Mover(float delta_tiempo) {
    // posicion += velocidad * dt, se multiplica por dt para que avance igual a 30 o a 144 fps
    posicion = Vector2Add(posicion, Vector2Scale(velocidad, delta_tiempo));

    const float direccion_giro = (velocidad.x >= 0.0f) ? 1.0f : -1.0f;
    angulo += Vector2Length(velocidad) * delta_tiempo / radio * RAD2DEG * giro * direccion_giro;   // distancia recorrida entre radio da cuanto giro, puro visual

    // friccion exponencial, cada frame se queda con un porcentaje de la velocidad, con exp no depende de los fps
    velocidad = Vector2Scale(velocidad, std::exp(-friccion * delta_tiempo));
    if (Vector2Length(velocidad) < velocidad_minima) Detener();
}

void Entidad::Impulso(Vector2 impulso) {
    // no hay aceleracion continua, el tiro es un impulso de golpe, velocidad += impulso / masa, por eso lo pesado casi no se mueve
    velocidad = Vector2Add(velocidad, Vector2Scale(impulso, 1.0f / masa));
}

void Entidad::Colocar(Vector2 nueva_posicion) {
    posicion = nueva_posicion;
    Detener();
}

void Entidad::Empujar(Vector2 desplazamiento) {   // mueve sin tocar la velocidad, solo para despegar cosas encimadas
    posicion = Vector2Add(posicion, desplazamiento);
}

float Entidad::Rebotar(Vector2 normal, float restitucion) {
    // el punto con la normal da cuanto va hacia la pared, si es positivo ya se esta alejando
    const float velocidad_hacia_pared = Vector2DotProduct(velocidad, normal);
    if (velocidad_hacia_pared >= 0.0f) return 0.0f;
    velocidad = Vector2Subtract(velocidad, Vector2Scale(normal, (1.0f + restitucion) * velocidad_hacia_pared));   // le quito esa parte y la regreso volteada por la restitucion, lo de lado se queda igual
    return -velocidad_hacia_pared;   // regreso que tan fuerte pego para el volumen del sonido
}
