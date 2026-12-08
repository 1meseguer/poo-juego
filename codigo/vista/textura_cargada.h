#ifndef TEXTURA_CARGADA_H
#define TEXTURA_CARGADA_H

#include "raylib.h"

// sube la imagen a la gpu en el constructor y la suelta en el destructor, asi nunca queda una textura cargada de mas
class TexturaCargada {
public:
    explicit TexturaCargada(Image imagen);
    ~TexturaCargada();
    TexturaCargada(const TexturaCargada&) = delete;   // sin copias, si no se descargaria la misma textura dos veces
    TexturaCargada& operator=(const TexturaCargada&) = delete;

    const Texture2D& Obtener() const { return textura; }

private:
    Texture2D textura{};
};

#endif
