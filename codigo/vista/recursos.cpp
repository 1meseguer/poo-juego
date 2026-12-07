#include "vista/recursos.h"
#include "nucleo/rutas.h"
#include <initializer_list>

Recursos::Recursos() {
    for (const char* nombre : {"totopo_rojo", "totopo_azul", "balon", "rebotador", "cancha", "logo"}) Cargar(nombre);
}

void Recursos::Cargar(const std::string& nombre) {
    const std::string ruta = BuscarAsset(nombre, {".png"});
    if (ruta.empty()) return;   // La vista dibujara un respaldo
    Image imagen = LoadImage(ruta.c_str());
    if (imagen.data == nullptr) return;
    texturas[nombre] = std::make_unique<TexturaPixelable>(imagen);
}

const Texture2D* Recursos::Textura(const std::string& nombre) const {
    auto encontrada = texturas.find(nombre);
    return (encontrada == texturas.end()) ? nullptr : &encontrada->second->Obtener();
}
