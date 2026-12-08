#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include <vector>
#include "raylib.h"
#include "logica/partida.h"

struct Punteria {   //  para dibujar la flecha
    bool activa = false;
    int indice_ficha = -1;
    Vector2 direccion{1.0f, 0.0f};
    float potencia = 0.0f;
};

// base abstracta de quien mueve un equipo, la pantalla de juego no sabe si es humano o lo que sea
class Controlador {
public:
    explicit Controlador(int equipo) : equipo(equipo) {}   // cada controlador nace sabiendo de que equipo es
    virtual ~Controlador() = default;   // virtual si o si, se borran desde unique_ptr a la base y sin esto no se limpia la hija

    virtual void Pensar(Partida& partida) = 0;   // polimorfismo, se llama igual para los dos y cada tipo decide que hacer
    virtual const char* Nombre() const = 0;

    int Equipo() const { return equipo; }
    const Punteria& GetPunteria() const { return punteria; }

protected:
    std::vector<int> MisFichas(const Partida& partida) const;   // protected para que lo usen las hijas

    int equipo;
    Punteria punteria;   // la hija la llena y la vista la lee
};

#endif
