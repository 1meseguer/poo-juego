#ifndef RUTAS_H
#define RUTAS_H

#include <initializer_list>
#include <string>

// prueba varias carpetas porque vs y vscode corren el exe desde lugares distintos, regresa vacio si no existe
std::string BuscarAsset(const std::string& nombre, std::initializer_list<const char*> extensiones = {""});

#endif
