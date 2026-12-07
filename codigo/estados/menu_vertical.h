#ifndef MENU_VERTICAL_H
#define MENU_VERTICAL_H

#include <string>
#include <vector>
#include "raylib.h"

class Audio;

// Columna de botones que se maneja con teclado (arriba/abajo, ENTER) y mouse.
// La usan el menu principal, la seleccion de partido y la configuracion.
class MenuVertical {
public:
    MenuVertical(int cantidad, float primer_y, bool usar_w_s = true);

    // Devuelve el boton activado este frame (ENTER, ESPACIO o click), o -1.
    int Actualizar(Audio& audio);
    // -1 izquierda, 1 derecha, 0 nada (para cambiar valores como el pixelado)
    int DireccionHorizontal() const;

    void Dibujar(const std::vector<std::string>& textos) const;
    Rectangle Boton(int indice) const;
    int Seleccion() const { return seleccion; }
    void Seleccionar(int indice) { seleccion = indice; }

private:
    int cantidad;
    float primer_y;
    bool usar_w_s;   // false cuando hay que escribir texto (W y S son letras)
    int seleccion = 0;
};

#endif
