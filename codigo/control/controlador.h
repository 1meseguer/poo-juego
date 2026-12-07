#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include <vector>
#include "raylib.h"
#include "logica/partida.h"

// Un tiro: que ficha y con que impulso.
struct Tiro {
    int indice_ficha;
    Vector2 impulso;
};

// Lo que la vista necesita para dibujar la flecha que se esta apuntando.
struct Punteria {
    bool activa = false;
    int indice_ficha = -1;
    Vector2 direccion{1.0f, 0.0f};   // Vector de largo 1
    float potencia = 0.0f;           // De 0 a 1
};

// Clase base abstracta: "alguien que planea los tiros de un equipo".
// EstadoJuego no sabe si detras hay una persona o la IA (polimorfismo).
class Controlador {
public:
    explicit Controlador(int equipo) : equipo(equipo) {}
    virtual ~Controlador() = default;

    // Se llama cada frame. Planea tiros con partida.PlanearTiro()
    // y avisa que termino con partida.TerminarTurno().
    virtual void Pensar(Partida& partida, float delta_tiempo) = 0;
    virtual const char* Nombre() const = 0;

    int Equipo() const { return equipo; }
    const Punteria& GetPunteria() const { return punteria; }

protected:
    std::vector<int> MisFichas(const Partida& partida) const;  // Indices en Partida::Fichas()

    int equipo;
    Punteria punteria;
};

#endif
