#ifndef TEXTURA_CARGADA_H
#define TEXTURA_CARGADA_H

#include "raylib.h"


class TexturaCargada {
public:
    explicit TexturaCargada(Image imagen);
    ~TexturaCargada();
    TexturaCargada(const TexturaCargada&) = delete;  
    TexturaCargada& operator=(const TexturaCargada&) = delete;

    const Texture2D& Obtener() const { return textura; }

private:
    Texture2D textura{};
};

#endif
