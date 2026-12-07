#include "logica/fisica.h"
#include "raymath.h"
#include <initializer_list>

namespace {
constexpr float restitucion_banda = 0.75f;
constexpr float restitucion_red = 0.3f;
constexpr float radio_poste = 5.0f;

// Choque contra un punto fijo (un poste)
float ColisionPoste(Entidad& entidad, Vector2 poste) {
    const Vector2 separacion = Vector2Subtract(entidad.Posicion(), poste);
    const float distancia = Vector2Length(separacion);
    const float distancia_minima = entidad.Radio() + radio_poste;
    if (distancia >= distancia_minima || distancia < 0.0001f) return 0.0f;
    const Vector2 normal = Vector2Scale(separacion, 1.0f / distancia);
    entidad.Empujar(Vector2Scale(normal, distancia_minima - distancia));
    return entidad.Rebotar(normal, restitucion_banda);
}

// Si la entidad se paso de un limite, la regresa y la hace rebotar
float RebotarSiSePaso(Entidad& entidad, float sobrante, Vector2 normal, float restitucion) {
    if (sobrante <= 0.0f) return 0.0f;
    entidad.Empujar(Vector2Scale(normal, sobrante));
    return entidad.Rebotar(normal, restitucion);
}
}

namespace fisica {

float ColisionEntidades(Entidad& primera, Entidad& segunda, float restitucion) {
    const Vector2 separacion = Vector2Subtract(segunda.Posicion(), primera.Posicion());
    const float distancia = Vector2Length(separacion);
    const float distancia_minima = primera.Radio() + segunda.Radio();
    if (distancia >= distancia_minima) return 0.0f;

    const Vector2 normal = (distancia > 0.0001f) ? Vector2Scale(separacion, 1.0f / distancia) : Vector2{1.0f, 0.0f};

    // 1) Separarlas. La mas ligera se mueve mas.
    const float inversa_primera = 1.0f / primera.Masa();
    const float inversa_segunda = 1.0f / segunda.Masa();
    const float suma_inversas = inversa_primera + inversa_segunda;
    const float encimado = distancia_minima - distancia;
    primera.Empujar(Vector2Scale(normal, -encimado * inversa_primera / suma_inversas));
    segunda.Empujar(Vector2Scale(normal, encimado * inversa_segunda / suma_inversas));

    // 2) Intercambiar impulso sobre la linea que une sus centros
    const float velocidad_relativa = Vector2DotProduct(Vector2Subtract(segunda.Velocidad(), primera.Velocidad()), normal);
    if (velocidad_relativa > 0.0f) return 0.0f;   // Ya se estan separando

    const float impulso = -(1.0f + restitucion) * velocidad_relativa / suma_inversas;
    primera.Impulso(Vector2Scale(normal, -impulso));
    segunda.Impulso(Vector2Scale(normal, impulso));
    return -velocidad_relativa;
}

float ColisionBordes(Entidad& entidad, const Campo& campo, bool puede_entrar_a_porteria) {
    const float radio = entidad.Radio();
    float impacto = 0.0f;

    if (puede_entrar_a_porteria) {
        for (float x : {campo.Izquierda(), campo.Derecha()})
            for (float y : {campo.PosteDeArriba(), campo.PosteDeAbajo()})
                impacto += ColisionPoste(entidad, {x, y});
    }

    Vector2 posicion = entidad.Posicion();
    const bool frente_a_porteria = posicion.y > campo.PosteDeArriba() && posicion.y < campo.PosteDeAbajo();
    const bool dentro_de_la_red = posicion.x < campo.Izquierda() || posicion.x > campo.Derecha();

    // Dentro de una red (solo el balon llega aqui): rebota con el fondo y los lados
    if (puede_entrar_a_porteria && frente_a_porteria && dentro_de_la_red) {
        const bool red_izquierda = posicion.x < campo.Izquierda();
        const float fondo = red_izquierda ? campo.Izquierda() - campo.fondo_porteria : campo.Derecha() + campo.fondo_porteria;
        if (red_izquierda) impacto += RebotarSiSePaso(entidad, fondo + radio - posicion.x, {1, 0}, restitucion_red);
        else impacto += RebotarSiSePaso(entidad, posicion.x - (fondo - radio), {-1, 0}, restitucion_red);
        posicion = entidad.Posicion();
        impacto += RebotarSiSePaso(entidad, campo.PosteDeArriba() - (posicion.y - radio), {0, 1}, restitucion_red);
        impacto += RebotarSiSePaso(entidad, (posicion.y + radio) - campo.PosteDeAbajo(), {0, -1}, restitucion_red);
        return impacto;
    }

    // Bandas de arriba y abajo
    impacto += RebotarSiSePaso(entidad, campo.Arriba() - (posicion.y - radio), {0, 1}, restitucion_banda);
    impacto += RebotarSiSePaso(entidad, (posicion.y + radio) - campo.Abajo(), {0, -1}, restitucion_banda);

    // Bandas de los lados (el balon puede pasar por la boca de la porteria)
    posicion = entidad.Posicion();
    if (!(puede_entrar_a_porteria && frente_a_porteria)) {
        impacto += RebotarSiSePaso(entidad, campo.Izquierda() - (posicion.x - radio), {1, 0}, restitucion_banda);
        impacto += RebotarSiSePaso(entidad, (posicion.x + radio) - campo.Derecha(), {-1, 0}, restitucion_banda);
    }
    return impacto;
}

int DetectarGol(const Entidad& balon, const Campo& campo) {
    const Vector2 posicion = balon.Posicion();
    const float radio = balon.Radio();
    if (posicion.y < campo.PosteDeArriba() || posicion.y > campo.PosteDeAbajo()) return -1;
    if (posicion.x + radio < campo.Izquierda()) return 1;   // Entro completo a la porteria roja: anota azul
    if (posicion.x - radio > campo.Derecha()) return 0;     // Entro completo a la porteria azul: anota rojo
    return -1;
}

}
