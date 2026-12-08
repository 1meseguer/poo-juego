#ifndef E_MENU_H
#define E_MENU_H

#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "vista/recursos.h"
#include "vista/fondo_menu.h"

class EstadoMenu : public Estado {
public:
    explicit EstadoMenu(Juego& juego);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    void DibujarLogo() const;

    MenuVertical botones;
    Recursos recursos;
    FondoMenu fondo;
    float tiempo = 0.0f;
};

void DibujarFondoDeMenu(const FondoMenu& fondo, float tiempo);

#endif
