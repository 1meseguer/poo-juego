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

// base abstracta de quien mueve un equipo
class Controlador {
public:
    explicit Controlador(int equipo) : equipo(equipo) {}   
    virtual ~Controlador() = default; 

    virtual void Pensar(Partida& partida) = 0;   
    virtual const char* Nombre() const = 0;

    int Equipo() const { return equipo; }
    const Punteria& GetPunteria() const { return punteria; }

protected:
    std::vector<int> MisFichas(const Partida& partida) const;  

    int equipo;
    Punteria punteria;  
};

#endif
