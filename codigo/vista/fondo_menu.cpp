#include "vista/fondo_menu.h"
#include "nucleo/pantalla.h"
#include "nucleo/rutas.h"
#include <algorithm>

FondoMenu::FondoMenu() {
    const std::string carpeta_video = BuscarAsset("menu/video");
    if (!carpeta_video.empty()) {
        FilePathList archivos = LoadDirectoryFiles(carpeta_video.c_str());
        for (unsigned int indice = 0; indice < archivos.count; ++indice)
            if (IsFileExtension(archivos.paths[indice], ".png;.jpg;.jpeg;.PNG;.JPG;.JPEG"))
                cuadros_de_video.emplace_back(archivos.paths[indice]);
        UnloadDirectoryFiles(archivos);
        std::sort(cuadros_de_video.begin(), cuadros_de_video.end());   // por nombre, los cuadros tienen que ir numerados con ceros 001 002
        if (!cuadros_de_video.empty()) { CargarCuadroDeVideo(0); return; }
    }

    const std::string ruta_foto = BuscarAsset("fondo_menu", {".png", ".jpg"});
    if (ruta_foto.empty()) return;
    Image imagen = LoadImage(ruta_foto.c_str());
    if (imagen.data != nullptr) foto = std::make_unique<TexturaCargada>(imagen);   // si no sale revisar que sea png o jpg de verdad y no webp renombrado
}

FondoMenu::~FondoMenu() {
    if (cuadro_actual.id != 0) UnloadTexture(cuadro_actual);
}

void FondoMenu::CargarCuadroDeVideo(int indice) {
    Image imagen = LoadImage(cuadros_de_video[indice].c_str());
    if (imagen.data == nullptr) return;
    ImageFormat(&imagen, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);   // todos los cuadros en el mismo formato para poder reusar la textura

    if (cuadro_actual.id != 0 && imagen.width == cuadro_actual.width && imagen.height == cuadro_actual.height) {
        UpdateTexture(cuadro_actual, imagen.data);   // mismo tamaño, se reusa la textura en vez de crear una cada cuadro
    } else {
        if (cuadro_actual.id != 0) UnloadTexture(cuadro_actual);
        cuadro_actual = LoadTextureFromImage(imagen);
        SetTextureFilter(cuadro_actual, TEXTURE_FILTER_BILINEAR);
    }
    UnloadImage(imagen);
}

void FondoMenu::Actualizar(float delta_tiempo) {
    if (cuadros_de_video.empty()) return;
    tiempo_del_cuadro += delta_tiempo;   // se acumula dt y cuando pasa la duracion de un cuadro avanza, asi va a 24 fps aunque el juego vaya a 60
    if (tiempo_del_cuadro < 1.0f / cuadros_por_segundo) return;
    tiempo_del_cuadro = 0.0f;
    indice_cuadro = (indice_cuadro + 1) % static_cast<int>(cuadros_de_video.size());
    CargarCuadroDeVideo(indice_cuadro);
}

bool FondoMenu::Dibujar() const {
    const Texture2D* textura = foto ? &foto->Obtener() : (cuadro_actual.id != 0 ? &cuadro_actual : nullptr);
    if (textura == nullptr) return false;

    // max y no min para que cubra toda la pantalla aunque se corte un pedazo
    const float escala = std::max(static_cast<float>(pantalla::ancho) / textura->width, static_cast<float>(pantalla::alto) / textura->height);
    const float ancho = textura->width * escala, alto = textura->height * escala;
    DrawTexturePro(*textura, {0, 0, (float)textura->width, (float)textura->height},
                   {(pantalla::ancho - ancho) / 2.0f, (pantalla::alto - alto) / 2.0f, ancho, alto}, {0, 0}, 0.0f, WHITE);
    DrawRectangleGradientV(0, 0, pantalla::ancho, pantalla::alto, Color{0, 0, 0, 90}, Color{0, 0, 0, 170});
    return true;
}
