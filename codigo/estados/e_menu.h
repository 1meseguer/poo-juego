#ifndef E_MENU_H
#define E_MENU_H

#include "nucleo/estado.h"

class EstadoMenu : public Estado {
public:
    using Estado::Estado;

    void Actualizar(float dt) override;
    void Dibujar() override;

private:
    void Activar(int i);

    int selecc = 0;
};

#endif