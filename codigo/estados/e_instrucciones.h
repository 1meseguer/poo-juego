#ifndef E_INSTRUCCIONES_H
#define E_INSTRUCCIONES_H

#include "nucleo/estado.h"
#include "vista/fondo_menu.h"

// Explica el objetivo, los turnos y los controles.
// Se abre desde el menu (INSTRUCCIONES) o desde la configuracion (CONTROLES).
class EstadoInstrucciones : public Estado {
public:
    EstadoInstrucciones(Juego& juego, bool volver_a_configuracion);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    bool volver_a_configuracion;
    FondoMenu fondo;
    float tiempo = 0.0f;
};

#endif
