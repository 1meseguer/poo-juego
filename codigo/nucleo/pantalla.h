#ifndef PANTALLA_H
#define PANTALLA_H

// Todo el juego se programa en coordenadas logicas de 1280x720, pero se
// dibuja a 1920x1080 (1080p) con un zoom de 1.5, asi se ve nitido.
// Despues esa imagen se ajusta a la ventana o a la pantalla completa.
namespace pantalla {
constexpr int ancho = 1280;
constexpr int alto = 720;
constexpr int ancho_interno = 1920;
constexpr int alto_interno = 1080;
}

#endif
