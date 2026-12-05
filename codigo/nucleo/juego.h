#ifndef JUEGO_H
#define JUEGO_H

#include <memory>
#include "nucleo/estado.h"

class Juego {
public:
    Juego(int ancho, int alto, const char* titulo);
    ~Juego();

    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

    void Ejecucion();

    template <typename T>
    void CambiarEstado() {
        e_siguiente = std::make_unique<T>(*this);
    }

    void Salir() { ejecutandose = false; }

private:
    std::unique_ptr<Estado> e_actual;
    std::unique_ptr<Estado> e_siguiente;
    bool ejecutandose = true;
};

#endif