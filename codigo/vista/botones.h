#ifndef BOTONES_H
#define BOTONES_H

#include "raylib.h"

// Colores compartidos y botones de las pantallas.
// El fondo de cada boton es una imagen, asi el filtro pixelado tambien lo afecta.
namespace vista {
constexpr Color rojo_equipo{214, 40, 52, 255};
constexpr Color azul_equipo{40, 100, 220, 255};
constexpr Color amarillo{255, 196, 64, 255};
constexpr Color cafe_oscuro{40, 20, 10, 255};
constexpr Color gris_boton{40, 40, 60, 255};

inline Color ColorEquipo(int equipo) { return equipo == 0 ? rojo_equipo : azul_equipo; }

void DibujarFondoBoton(Rectangle boton, Color relleno);                 // Relleno con borde negro
void DibujarBoton(Rectangle boton, const char* texto, bool seleccionado);
void DibujarFlechasLaterales(Rectangle boton, bool seleccionado);       // Indica "cambia con izquierda/derecha"
void DescargarBotones();                                                // Antes de cerrar la ventana
}

#endif
