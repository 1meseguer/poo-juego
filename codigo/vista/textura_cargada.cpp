#include "vista/textura_cargada.h"

TexturaCargada::TexturaCargada(Image imagen) {
    textura = LoadTextureFromImage(imagen);
    UnloadImage(imagen);   
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(textura, TEXTURE_WRAP_CLAMP);   
}

TexturaCargada::~TexturaCargada() {
    if (textura.id != 0) UnloadTexture(textura);
}
