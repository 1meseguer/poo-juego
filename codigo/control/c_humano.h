#ifndef C_HUMANO_H
#define C_HUMANO_H

#include <string>
#include "control/controlador.h"
#include "logica/apuntar.h"

// hereda equipo y punteria, solo le agrega el mouse y el nombre
class ControladorHumano : public Controlador {
public:
    ControladorHumano(int equipo, std::string nombre);

    void Pensar(Partida& partida) override;   // override de la virtual, aqui se lee el mouse
    const char* Nombre() const override { return nombre.c_str(); }

private:
    std::string nombre;
    Apuntar apuntar;
    int ficha_agarrada = -1;
};

#endif
