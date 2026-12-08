#ifndef MENU_VERTICAL_H
#define MENU_VERTICAL_H

#include <string>
#include <vector>
#include "raylib.h"

class Audio;

// no es pantalla, es una pieza que usan casi todas, composicion y no herencia
class MenuVertical {
public:
    MenuVertical(int cantidad, float primer_y, bool usar_w_s = true);

    int Actualizar(Audio& audio);   // regresa el boton que se activo o -1
    int DireccionHorizontal() const;   // -1 0 o 1, para las flechas de volumen y pantalla completa

    void Dibujar(const std::vector<std::string>& textos) const;
    Rectangle Boton(int indice) const;
    int Seleccion() const { return seleccion; }
    void Seleccionar(int indice) { seleccion = indice; }

private:
    int cantidad;
    float primer_y;
    bool usar_w_s;
    int seleccion = 0;
};

#endif
