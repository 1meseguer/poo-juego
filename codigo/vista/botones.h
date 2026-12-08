#ifndef BOTONES_H
#define BOTONES_H

#include "raylib.h"

namespace vista {
// colores de todo el juego, si se cambian aqui cambian en todas las pantallas
constexpr Color rojo_equipo{214, 40, 52, 255};
constexpr Color azul_equipo{40, 100, 220, 255};
constexpr Color amarillo{255, 196, 64, 255};
constexpr Color cafe_oscuro{40, 20, 10, 255};
constexpr Color gris_boton{40, 40, 60, 255};

inline Color ColorEquipo(int equipo) { return equipo == 0 ? rojo_equipo : azul_equipo; }

void DibujarFondoBoton(Rectangle boton, Color relleno);
void DibujarBoton(Rectangle boton, const char* texto, bool seleccionado);
void DibujarFlechasLaterales(Rectangle boton, bool seleccionado);
}

#endif
