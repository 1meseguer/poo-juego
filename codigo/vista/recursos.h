#ifndef RECURSOS_H
#define RECURSOS_H

#include <map>
#include <memory>
#include <string>
#include "raylib.h"
#include "vista/pixelado.h"

// Carga las imagenes de assets/ (RAII: se liberan en el destructor).
// Si falta un archivo, Textura() devuelve nullptr y la vista usa un respaldo.
// Las texturas respetan el filtro pixelado.
class Recursos {
public:
    Recursos();

    const Texture2D* Textura(const std::string& nombre) const;

private:
    void Cargar(const std::string& nombre);

    std::map<std::string, std::unique_ptr<TexturaPixelable>> texturas;
};

#endif
