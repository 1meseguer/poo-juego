#ifndef E_INSTRUCCIONES_H
#define E_INSTRUCCIONES_H

#include "nucleo/estado.h"
#include "vista/fondo_menu.h"

class EstadoInstrucciones : public Estado {
public:
    EstadoInstrucciones(Juego& juego, bool volver_a_configuracion);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    bool volver_a_configuracion;   // se puede entrar desde el menu o desde config
    FondoMenu fondo;
    float tiempo = 0.0f;
};

#endif
