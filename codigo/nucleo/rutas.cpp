#include "nucleo/rutas.h"
#include "raylib.h"

std::string BuscarAsset(const std::string& nombre, std::initializer_list<const char*> extensiones) {
    const std::string carpetas[] = {std::string(GetApplicationDirectory()) + "assets/", "assets/", "../assets/"};
    for (const std::string& carpeta : carpetas)
        for (const char* extension : extensiones) {
            const std::string ruta = carpeta + nombre + extension;
            if (FileExists(ruta.c_str()) || DirectoryExists(ruta.c_str())) return ruta;
        }
    return "";
}
