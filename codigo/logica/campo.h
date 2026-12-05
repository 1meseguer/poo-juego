#ifndef CAMPO_H
#define CAMPO_H

#include "raylib.h"

struct Campo {
    Rectangle area {50.0f, 80.0f, 700.0f, 440.0f};
    float porteria_ancho = 120.0f;
    float porteria_fondo  = 30.0f;
};

#endif