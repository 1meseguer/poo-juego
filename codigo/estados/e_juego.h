#ifndef E_JUEGO_H
#define E_JUEGO_H

#include "nucleo/estado.h"
#include "logica/campo.h"
#include "logica/apuntar.h"
#include "entidades/ficha.h"

class EstadoJuego : public Estado {
public:
    explicit EstadoJuego(Juego &juego);

    void Actualizar(float dt) override;
    void Dibujar() override;

private:
    Vector2 Centro() const;

    Campo campo;
    Ficha ficha;
    Apuntar apuntar;
};

#endif