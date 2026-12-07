#ifndef TEXTO_H
#define TEXTO_H

#include "raylib.h"

// Funciones para escribir texto centrado con las fuentes del juego.
// Las letras que tu fuente no trae se dibujan con la fuente de raylib.
namespace vista {
void TextoCentradoConFuente(Font fuente, const char* texto, float centro_x, float y, int tamano, Color color);
void TextoCentrado(const char* texto, float centro_x, float y, int tamano, Color color);     // Fuente de texto
void TextoConSombra(const char* texto, float centro_x, float y, int tamano, Color color);    // Fuente de titulo
float AnchoTexto(const char* texto, int tamano);

// Reduce el tamano hasta que el texto quepa en ancho_maximo (para nombres largos)
int TamanoQueCabe(const char* texto, int tamano, float ancho_maximo);
void TextoAjustado(const char* texto, float centro_x, float centro_y, int tamano, float ancho_maximo, Color color);
}

#endif
