#ifndef FUENTES_H
#define FUENTES_H

#include "raylib.h"

// static igual que el fondo, solo hay dos fuentes para todo
class Fuentes {
public:
    static void Cargar();
    static void Descargar();

    static Font Titulo() { return titulo; }
    static Font Texto() { return texto; }
    static bool TieneLetra(Font fuente, int letra);   // si la fuente no trae la letra se usa la de raylib y ya no salen signos de interrogacion

private:
    static Font CargarUna(const char* nombre, bool letras_que_tiene[256]);

    static Font titulo;
    static Font texto;
    static bool titulo_tiene[256];
    static bool texto_tiene[256];
};

#endif
