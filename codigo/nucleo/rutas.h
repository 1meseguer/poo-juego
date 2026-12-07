#ifndef RUTAS_H
#define RUTAS_H

#include <initializer_list>
#include <string>

// Busca un archivo o carpeta de assets/ junto al ejecutable, en la carpeta
// actual o en la de arriba. Devuelve la ruta completa, o "" si no existe.
// Ejemplo: BuscarAsset("audio/musica", {".ogg", ".mp3", ".wav"})
std::string BuscarAsset(const std::string& nombre, std::initializer_list<const char*> extensiones = {""});

#endif
