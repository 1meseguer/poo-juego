#ifndef PIXELADO_H
#define PIXELADO_H

#include "raylib.h"

// Filtro pixelado que SOLO afecta a las texturas (sprites, cancha, fondo, logo).
// Las letras, lineas y botones se siguen dibujando nitidos.
namespace pixelado {
constexpr int cantidad_niveles = 5;
int Nivel();                       // 0 = apagado, 1 = x1.1, 2 = x1.5, 3 = x2, 4 = x3
void FijarNivel(int nivel);
const char* Nombre(int nivel);     // "NO", "x1.1", "x1.5", "x2", "x3"
Image Pixelar(const Image& original, int nivel);   // Copia reducida (dibujarla con TEXTURE_FILTER_POINT)
}

// Una imagen que se muestra normal o pixelada segun pixelado::Nivel().
// Guarda la imagen original y rehace la textura solo cuando cambia el nivel.
class TexturaPixelable {
public:
    explicit TexturaPixelable(Image imagen);   // Se queda con la imagen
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
