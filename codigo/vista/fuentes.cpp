#include "vista/fuentes.h"
#include "nucleo/rutas.h"
#include <cstring>
#include <string>
#include <vector>

Font Fuentes::titulo{};
Font Fuentes::texto{};
bool Fuentes::titulo_tiene[256]{};
bool Fuentes::texto_tiene[256]{};

namespace {
constexpr int tamano_de_carga = 96;          // Grande para que se vea nitida al escalar
constexpr int letra_que_no_existe = 0xE000;  // Uso privado de Unicode: ninguna fuente la trae

bool MismaImagen(const Image& primera, const Image& segunda) {
    if (primera.width != segunda.width || primera.height != segunda.height) return false;
    if (primera.data == nullptr || segunda.data == nullptr) return primera.data == segunda.data;
    return std::memcmp(primera.data, segunda.data, primera.width * primera.height) == 0;
}
}

Font Fuentes::CargarUna(const char* nombre, bool letras_que_tiene[256]) {
    for (int letra = 0; letra < 256; ++letra) letras_que_tiene[letra] = true;
    const std::string ruta = BuscarAsset(std::string("fonts/") + nombre, {".ttf", ".otf"});
    if (ruta.empty()) return GetFontDefault();

    // Letras 32-255 (incluye acentos, ñ, ¡ y ¿) y al final una que no existe en ninguna fuente
    std::vector<int> letras;
    for (int letra = 32; letra <= 255; ++letra) letras.push_back(letra);
    letras.push_back(letra_que_no_existe);
    Font fuente = LoadFontEx(ruta.c_str(), tamano_de_carga, letras.data(), static_cast<int>(letras.size()));
    if (fuente.texture.id == 0) return GetFontDefault();
    SetTextureFilter(fuente.texture, TEXTURE_FILTER_BILINEAR);

    // Si una letra se dibuja igual que la que no existe (o vacia), la fuente no la trae
    const Image& imagen_faltante = fuente.glyphs[fuente.glyphCount - 1].image;
    for (int indice = 0; indice < fuente.glyphCount - 1; ++indice) {
        const int letra = fuente.glyphs[indice].value;
        const Image& imagen = fuente.glyphs[indice].image;
        const bool vacia = imagen.data == nullptr || imagen.width == 0;
        if (letra != ' ' && (vacia || MismaImagen(imagen, imagen_faltante))) letras_que_tiene[letra] = false;
    }
    return fuente;
}

void Fuentes::Cargar() {
    titulo = CargarUna("titulo", titulo_tiene);
    texto = CargarUna("texto", texto_tiene);
}

void Fuentes::Descargar() {
    const unsigned int id_por_defecto = GetFontDefault().texture.id;
    if (titulo.texture.id != id_por_defecto) UnloadFont(titulo);
    if (texto.texture.id != id_por_defecto) UnloadFont(texto);
}

bool Fuentes::TieneLetra(Font fuente, int letra) {
    if (letra < 0 || letra > 255) return false;
    if (fuente.texture.id == titulo.texture.id) return titulo_tiene[letra];
    if (fuente.texture.id == texto.texture.id) return texto_tiene[letra];
    return true;
}
