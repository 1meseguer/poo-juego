#include "logica/fisica.h"
#include "raymath.h"
#include <initializer_list>

namespace {
constexpr float restitucion_banda = 0.75f;
constexpr float restitucion_red = 0.3f;   // la red casi no rebota para que el balon se quede adentro
constexpr float radio_poste = 5.0f;

float ColisionPoste(Entidad& entidad, Vector2 poste) {
    const Vector2 separacion = Vector2Subtract(entidad.Posicion(), poste);
    const float distancia = Vector2Length(separacion);
    const float distancia_minima = entidad.Radio() + radio_poste;
    if (distancia >= distancia_minima || distancia < 0.0001f) return 0.0f;
    // normal del poste hacia la entidad, ya normalizada
    const Vector2 normal = Vector2Scale(separacion, 1.0f / distancia);
    entidad.Empujar(Vector2Scale(normal, distancia_minima - distancia));
    return entidad.Rebotar(normal, restitucion_banda);
}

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
    if (distancia >= distancia_minima) return 0.0f;   // no se tocan

    const Vector2 normal = (distancia > 0.0001f) ? Vector2Scale(separacion, 1.0f / distancia) : Vector2{1.0f, 0.0f};   // si estan exactamente encima la normal seria nan, mando una cualquiera

    // primero las despego, el mas ligero se mueve mas, por eso se reparte con la masa inversa
    const float inversa_primera = 1.0f / primera.Masa();
    const float inversa_segunda = 1.0f / segunda.Masa();
    const float suma_inversas = inversa_primera + inversa_segunda;
    const float encimado = distancia_minima - distancia;
    primera.Empujar(Vector2Scale(normal, -encimado * inversa_primera / suma_inversas));
    segunda.Empujar(Vector2Scale(normal, encimado * inversa_segunda / suma_inversas));

    // velocidad de una respecto a la otra sobre la normal, positiva es que ya se van separando
    const float velocidad_relativa = Vector2DotProduct(Vector2Subtract(segunda.Velocidad(), primera.Velocidad()), normal);
    if (velocidad_relativa > 0.0f) return 0.0f;

    // impulso del choque elastico, a cada una le toca el mismo pero en sentido contrario y impulso ya lo divide entre su masa
    const float impulso = -(1.0f + restitucion) * velocidad_relativa / suma_inversas;
    primera.Impulso(Vector2Scale(normal, -impulso));
    segunda.Impulso(Vector2Scale(normal, impulso));
    return -velocidad_relativa;
}

float ColisionBordes(Entidad& entidad, const Campo& campo, bool puede_entrar_a_porteria) {
    const float radio = entidad.Radio();
    float impacto = 0.0f;

    // postes primero para que el balon no se meta de lado
    if (puede_entrar_a_porteria) {
        for (float x : {campo.Izquierda(), campo.Derecha()})
            for (float y : {campo.PosteDeArriba(), campo.PosteDeAbajo()})
                impacto += ColisionPoste(entidad, {x, y});
    }

    Vector2 posicion = entidad.Posicion();
    const bool frente_a_porteria = posicion.y > campo.PosteDeArriba() && posicion.y < campo.PosteDeAbajo();
    const bool dentro_de_la_red = posicion.x < campo.Izquierda() || posicion.x > campo.Derecha();

    // ya adentro de la red solo choca con el fondo y los lados de la porteria
    if (puede_entrar_a_porteria && frente_a_porteria && dentro_de_la_red) {
        const bool red_izquierda = posicion.x < campo.Izquierda();
        const float fondo = red_izquierda ? campo.Izquierda() - campo.fondo_porteria : campo.Derecha() + campo.fondo_porteria;
        if (red_izquierda) impacto += RebotarSiSePaso(entidad, fondo + radio - posicion.x, {1, 0}, restitucion_red);
        else impacto += RebotarSiSePaso(entidad, posicion.x - (fondo - radio), {-1, 0}, restitucion_red);
        posicion = entidad.Posicion();
        // la posicion se relee antes porque el empujon contra el fondo ya la movio
        impacto += RebotarSiSePaso(entidad, campo.PosteDeArriba() - (posicion.y - radio), {0, 1}, restitucion_red);
        impacto += RebotarSiSePaso(entidad, (posicion.y + radio) - campo.PosteDeAbajo(), {0, -1}, restitucion_red);
        return impacto;
    }

    // bandas de arriba y abajo, la normal apunta hacia adentro de la cancha
    impacto += RebotarSiSePaso(entidad, campo.Arriba() - (posicion.y - radio), {0, 1}, restitucion_banda);
    impacto += RebotarSiSePaso(entidad, (posicion.y + radio) - campo.Abajo(), {0, -1}, restitucion_banda);

    posicion = entidad.Posicion();
    // frente a la porteria se deja pasar al balon por la linea de fondo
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
    if (posicion.x + radio < campo.Izquierda()) return 1;   // gol hasta que el balon entra completo, como en el futbol
    if (posicion.x - radio > campo.Derecha()) return 0;
    return -1;
}

}
