#include "entidades/entidad.h"
#include "raymath.h"
#include <cmath>

namespace {
constexpr float vel_min = 5.0f;  // Debajo de este valor esta detenido
}

Entidad::Entidad(Vector2 pos, float radio, float masa, float fricc)
    : pos(pos), radio(radio), masa(masa), fricc(fricc) {}

void Entidad::Mover(float dt) {
    pos = Vector2Add(pos, Vector2Scale(vel, dt));

    vel = Vector2Scale(vel, std::exp(-fricc * dt));

    if (Vector2Length(vel) < vel_min) vel = {0.0f, 0.0f};
}

void Entidad::Impulso(Vector2 impulso) {
    vel = Vector2Add(vel, Vector2Scale(impulso, 1.0f / masa));
}

void Entidad::Colocar(Vector2 pos) {
    pos = pos;
    vel = {0.0f, 0.0f};
}