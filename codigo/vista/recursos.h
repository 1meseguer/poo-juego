#ifndef RECURSOS_H
#define RECURSOS_H

#include <map>
#include <memory>
#include <string>
#include "raylib.h"
#include "vista/textura_cargada.h"

class Recursos {
public:
    Recursos();

    const Texture2D* Textura(const std::string& nombre) const;

private:
    void Cargar(const std::string& nombre);

    std::map<std::string, std::unique_ptr<TexturaCargada>> texturas;
};

#endif
