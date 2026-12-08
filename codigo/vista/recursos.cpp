#include "vista/recursos.h"
#include "nucleo/rutas.h"

Recursos::Recursos() {
    for (const char* nombre : {"totopo_rojo", "totopo_azul", "balon", "rebotador", "cancha", "logo"}) Cargar(nombre);   // si falta un png no pasa nada, se dibuja un circulo de su color
}

void Recursos::Cargar(const std::string& nombre) {
    const std::string ruta = BuscarAsset(nombre, {".png"});
    if (ruta.empty()) return;
    Image imagen = LoadImage(ruta.c_str());
    if (imagen.data == nullptr) return;
    texturas[nombre] = std::make_unique<TexturaCargada>(imagen);
}

const Texture2D* Recursos::Textura(const std::string& nombre) const {
    auto encontrada = texturas.find(nombre);
    return (encontrada == texturas.end()) ? nullptr : &encontrada->second->Obtener();   // nullptr significa que no hay imagen, siempre revisar antes de dibujar
}
