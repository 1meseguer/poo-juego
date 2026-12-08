#ifndef TEXTO_H
#define TEXTO_H

#include "raylib.h"

namespace vista {
void TextoCentradoConFuente(Font fuente, const char* texto, float centro_x, float y, int tamano, Color color);
void TextoCentrado(const char* texto, float centro_x, float y, int tamano, Color color);
void TextoConSombra(const char* texto, float centro_x, float y, int tamano, Color color);
float AnchoTexto(const char* texto, int tamano);

int TamanoQueCabe(const char* texto, int tamano, float ancho_maximo);
void TextoAjustado(const char* texto, float centro_x, float centro_y, int tamano, float ancho_maximo, Color color);
}

#endif
