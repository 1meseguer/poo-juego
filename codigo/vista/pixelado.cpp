#include "vista/pixelado.h"
#include <algorithm>

namespace {
int nivel_actual = 0;
}

namespace pixelado {
int Nivel() { return nivel_actual; }
void FijarNivel(int nivel) { nivel_actual = (nivel >= 0 && nivel < cantidad_niveles) ? nivel : 0; }

const char* Nombre(int nivel) {
    const char* nombres[cantidad_niveles] = {"NO", "x1.1", "x1.5", "x2", "x3"};
    return nombres[nivel];
}

Image Pixelar(const Image& original, int nivel) {
    Image copia = ImageCopy(original);
    // La imagen se reduce (nivel x 2) veces: x1.1 -> 1/2.2 de su tamano, x1.5 -> 1/3, x2 -> 1/4, x3 -> 1/6
    const float divisores[cantidad_niveles] = {1.0f, 2.2f, 3.0f, 4.0f, 6.0f};
    const float divisor = divisores[nivel];
    ImageResize(&copia, std::max(8, static_cast<int>(original.width / divisor)), std::max(8, static_cast<int>(original.height / divisor)));
    return copia;
}
}

TexturaPixelable::TexturaPixelable(Image imagen) : original(imagen) {}

TexturaPixelable::~TexturaPixelable() {
    if (textura.id != 0) UnloadTexture(textura);
    UnloadImage(original);
}

const Texture2D& TexturaPixelable::Obtener() const {
    const int nivel = pixelado::Nivel();
    if (nivel == nivel_aplicado) return textura;

    if (textura.id != 0) UnloadTexture(textura);
    if (nivel == 0) {
        textura = LoadTextureFromImage(original);
        SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    } else {
        Image pequena = pixelado::Pixelar(original, nivel);
        textura = LoadTextureFromImage(pequena);
        UnloadImage(pequena);
        SetTextureFilter(textura, TEXTURE_FILTER_POINT);   // Sin suavizado: se ven los cuadritos
    }
    SetTextureWrap(textura, TEXTURE_WRAP_CLAMP);   // Sin esto, el borde de abajo se mezcla con el de arriba
    nivel_aplicado = nivel;
    return textura;
}
