#ifndef CAMPO_H
#define CAMPO_H

#include "raylib.h"

// solo medidas, todo sale de area, si se mueve la cancha se cambia aqui
struct Campo {
    Rectangle area{140.0f, 120.0f, 1000.0f, 540.0f};
    float ancho_porteria = 170.0f;
    float fondo_porteria = 50.0f;

    Vector2 Centro() const { return {area.x + area.width / 2.0f, area.y + area.height / 2.0f}; }
    float Izquierda() const { return area.x; }
    float Derecha() const { return area.x + area.width; }
    float Arriba() const { return area.y; }
    float Abajo() const { return area.y + area.height; }

    float PosteDeArriba() const { return Centro().y - ancho_porteria / 2.0f; }
    float PosteDeAbajo() const { return Centro().y + ancho_porteria / 2.0f; }

    Rectangle Porteria(int equipo) const {   // equipo 0 defiende la izquierda y 1 la derecha
        const float x = (equipo == 0) ? Izquierda() - fondo_porteria : Derecha();
        return {x, PosteDeArriba(), fondo_porteria, ancho_porteria};
    }
};

#endif
