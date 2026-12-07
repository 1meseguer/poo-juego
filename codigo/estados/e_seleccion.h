#ifndef E_SELECCION_H
#define E_SELECCION_H

#include <string>
#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "vista/fondo_menu.h"

// Antes de jugar: escribir los nombres de los dos equipos.
class EstadoSeleccion : public Estado {
public:
    explicit EstadoSeleccion(Juego& juego);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    void Escribir(std::string& nombre);   // Lee el teclado y edita el nombre
    void IniciarPartido();

    MenuVertical botones;
    FondoMenu fondo;
    std::string nombre_rojo = "JUGADOR 1";
    std::string nombre_azul = "JUGADOR 2";
    float tiempo = 0.0f;
};

#endif
