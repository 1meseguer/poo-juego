#ifndef C_HUMANO_H
#define C_HUMANO_H

#include <string>
#include "control/controlador.h"
#include "logica/apuntar.h"

// Jugador humano: planea con el mouse (click en su totopo y arrastrar).
// Puede planear 0, 1, 2 o 3 fichas y termina con ENTER o el boton.
class ControladorHumano : public Controlador {
public:
    ControladorHumano(int equipo, std::string nombre);

    void Pensar(Partida& partida, float delta_tiempo) override;
    const char* Nombre() const override { return nombre.c_str(); }

private:
    std::string nombre;
    Apuntar apuntar;
    int ficha_agarrada = -1;   // Indice en Partida::Fichas() de la ficha que se esta arrastrando
};

#endif
