#ifndef FUENTES_H
#define FUENTES_H

#include "raylib.h"

// Tipografias del juego. Busca tus archivos en assets/fonts/:
//   titulo.ttf (o .otf)  -> titulos grandes
//   texto.ttf  (o .otf)  -> botones, marcador y textos chicos
// Si falta un archivo se usa la fuente de raylib.
// Tambien recuerda que letras NO trae cada fuente: esas se dibujan con la
// fuente de raylib, asi nunca aparece un "?" en su lugar.
class Fuentes {
public:
    static void Cargar();      // Despues de InitWindow
    static void Descargar();   // Antes de CloseWindow

    static Font Titulo() { return titulo; }
    static Font Texto() { return texto; }
    static bool TieneLetra(Font fuente, int letra);

private:
    static Font CargarUna(const char* nombre, bool letras_que_tiene[256]);

    static Font titulo;
    static Font texto;
    static bool titulo_tiene[256];
    static bool texto_tiene[256];
};

#endif
