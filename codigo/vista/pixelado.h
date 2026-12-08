#ifndef PIXELADO_H
#define PIXELADO_H

#include "raylib.h"

namespace pixelado {
constexpr int cantidad_niveles = 5;
int Nivel();                       
void FijarNivel(int nivel);
const char* Nombre(int nivel);     
Image Pixelar(const Image& original, int nivel);  
}


class TexturaPixelable {
public:
    explicit TexturaPixelable(Image imagen);  
    ~TexturaPixelable();
    TexturaPixelable(const TexturaPixelable&) = delete;
    TexturaPixelable& operator=(const TexturaPixelable&) = delete;

    const Texture2D& Obtener() const;

private:
    Image original;
    mutable Texture2D textura{};
    mutable int nivel_aplicado = -1;
};

#endif
