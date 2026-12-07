#ifndef E_CONFIGURACION_H
#define E_CONFIGURACION_H

#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "vista/fondo_menu.h"

// Controles, pantalla completa y pixelado (no, x2, x3).
class EstadoConfiguracion : public Estado {
public:
    explicit EstadoConfiguracion(Juego& juego);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    MenuVertical botones;
    FondoMenu fondo;
    float tiempo = 0.0f;
};

#endif
