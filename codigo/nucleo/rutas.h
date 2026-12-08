#ifndef RUTAS_H
#define RUTAS_H

#include <initializer_list>
#include <string>

std::string BuscarAsset(const std::string& nombre, std::initializer_list<const char*> extensiones = {""});

#endif
