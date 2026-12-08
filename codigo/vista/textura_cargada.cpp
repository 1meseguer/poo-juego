#include "vista/textura_cargada.h"

TexturaCargada::TexturaCargada(Image imagen) {
    textura = LoadTextureFromImage(imagen);
    UnloadImage(imagen);   // la imagen ya no hace falta, todo vive en la textura
    SetTextureFilter(textura, TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(textura, TEXTURE_WRAP_CLAMP);   // clamp o sale una rayita en las orillas del papel picado
}

TexturaCargada::~TexturaCargada() {
    if (textura.id != 0) UnloadTexture(textura);
}
