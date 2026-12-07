#include "vista/texto.h"
#include "vista/fuentes.h"
#include <cmath>

namespace {
// La fuente de raylib necesita mas espacio entre letras que una TTF
float Espaciado(Font fuente, int tamano) {
    return (fuente.texture.id == GetFontDefault().texture.id) ? tamano / 10.0f : tamano * 0.03f;
}

// Fuente con la que se dibuja una letra: la pedida si la trae, si no la de raylib
Font FuenteParaLetra(Font fuente, int letra) {
    return Fuentes::TieneLetra(fuente, letra) ? fuente : GetFontDefault();
}

float AvanceDeLetra(Font fuente, int letra, int tamano) {
    const int indice = GetGlyphIndex(fuente, letra);
    const float avance = fuente.glyphs[indice].advanceX != 0 ? fuente.glyphs[indice].advanceX : fuente.recs[indice].width;
    return avance * tamano / fuente.baseSize;
}

// Recorre el texto letra por letra; si dibujar es true tambien las pinta. Devuelve el ancho.
float RecorrerTexto(Font fuente, const char* texto, Vector2 posicion, int tamano, Color color, bool dibujar) {
    float x = posicion.x;
    bool primera = true;
    for (int bytes = 0; *texto != '\0'; texto += bytes) {
        const int letra = GetCodepointNext(texto, &bytes);
        const Font fuente_letra = FuenteParaLetra(fuente, letra);
        if (!primera) x += Espaciado(fuente_letra, tamano);
        if (dibujar && letra != ' ') DrawTextCodepoint(fuente_letra, letra, {x, posicion.y}, static_cast<float>(tamano), color);
        x += AvanceDeLetra(fuente_letra, letra, tamano);
        primera = false;
    }
    return x - posicion.x;
}
}

namespace vista {

void TextoCentradoConFuente(Font fuente, const char* texto, float centro_x, float y, int tamano, Color color) {
    const float ancho = RecorrerTexto(fuente, texto, {0, 0}, tamano, color, false);
    RecorrerTexto(fuente, texto, {std::round(centro_x - ancho / 2.0f), std::round(y)}, tamano, color, true);
}

void TextoCentrado(const char* texto, float centro_x, float y, int tamano, Color color) {
    TextoCentradoConFuente(Fuentes::Texto(), texto, centro_x, y, tamano, color);
}

void TextoConSombra(const char* texto, float centro_x, float y, int tamano, Color color) {
    TextoCentradoConFuente(Fuentes::Titulo(), texto, centro_x + 3, y + 3, tamano, Color{0, 0, 0, 140});
    TextoCentradoConFuente(Fuentes::Titulo(), texto, centro_x, y, tamano, color);
}

float AnchoTexto(const char* texto, int tamano) {
    return RecorrerTexto(Fuentes::Texto(), texto, {0, 0}, tamano, WHITE, false);
}

int TamanoQueCabe(const char* texto, int tamano, float ancho_maximo) {
    while (tamano > 10 && AnchoTexto(texto, tamano) > ancho_maximo) --tamano;
    return tamano;
}

void TextoAjustado(const char* texto, float centro_x, float centro_y, int tamano, float ancho_maximo, Color color) {
    const int tamano_final = TamanoQueCabe(texto, tamano, ancho_maximo);
    TextoCentrado(texto, centro_x, centro_y - tamano_final / 2.0f, tamano_final, color);
}

}
