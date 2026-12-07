#ifndef E_MENU_H
#define E_MENU_H

#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "vista/recursos.h"
#include "vista/fondo_menu.h"

// Portada: logo y botones JUGAR, INSTRUCCIONES, CONFIGURACION y SALIR.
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

// Fondo de las pantallas de menu: foto o video de fondo_menu, o si no hay,
// degradado con papel picado. Lo usan todas las pantallas de menu.
void DibujarFondoDeMenu(const FondoMenu& fondo, float tiempo);

#endif
