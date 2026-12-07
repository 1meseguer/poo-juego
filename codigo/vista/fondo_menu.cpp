#include "vista/fondo_menu.h"
#include "nucleo/pantalla.h"
#include "nucleo/rutas.h"
#include <algorithm>

FondoMenu::FondoMenu() {
    // 1) Video
    const std::string carpeta_video = BuscarAsset("menu/video");
    if (!carpeta_video.empty()) {
        FilePathList archivos = LoadDirectoryFiles(carpeta_video.c_str());
        for (unsigned int indice = 0; indice < archivos.count; ++indice)
            if (IsFileExtension(archivos.paths[indice], ".png;.jpg;.jpeg;.PNG;.JPG;.JPEG"))
                cuadros_de_video.emplace_back(archivos.paths[indice]);
        UnloadDirectoryFiles(archivos);
        std::sort(cuadros_de_video.begin(), cuadros_de_video.end());   // frame_0001, frame_0002...
        if (!cuadros_de_video.empty()) { CargarCuadroDeVideo(0); return; }
    }

    // 2) Foto
    const std::string ruta_foto = BuscarAsset("fondo_menu", {".png", ".jpg"});
    if (ruta_foto.empty()) return;
    Image imagen = LoadImage(ruta_foto.c_str());
    if (imagen.data != nullptr) foto = std::make_unique<TexturaPixelable>(imagen);
}

FondoMenu::~FondoMenu() {
    if (cuadro_actual.id != 0) UnloadTexture(cuadro_actual);
}

void FondoMenu::CargarCuadroDeVideo(int indice) {
    Image imagen = LoadImage(cuadros_de_video[indice].c_str());
    if (imagen.data == nullptr) return;
    ImageFormat(&imagen, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    // El video tambien respeta el filtro pixelado
    nivel_pixelado_del_cuadro = pixelado::Nivel();
    if (nivel_pixelado_del_cuadro > 0) {
        Image pequena = pixelado::Pixelar(imagen, nivel_pixelado_del_cuadro);
        UnloadImage(imagen);
        imagen = pequena;
    }

    // Si mide lo mismo que el anterior se reutiliza la textura (mas rapido)
    if (cuadro_actual.id != 0 && imagen.width == cuadro_actual.width && imagen.height == cuadro_actual.height) {
        UpdateTexture(cuadro_actual, imagen.data);
    } else {
        if (cuadro_actual.id != 0) UnloadTexture(cuadro_actual);
        cuadro_actual = LoadTextureFromImage(imagen);
    }
    SetTextureFilter(cuadro_actual, nivel_pixelado_del_cuadro > 0 ? TEXTURE_FILTER_POINT : TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(cuadro_actual, TEXTURE_WRAP_CLAMP);
    UnloadImage(imagen);
}

void FondoMenu::Actualizar(float delta_tiempo) {
    if (cuadros_de_video.empty()) return;
    if (nivel_pixelado_del_cuadro != pixelado::Nivel()) CargarCuadroDeVideo(indice_cuadro);   // Cambio el filtro

    const float duracion_cuadro = 1.0f / cuadros_por_segundo;
    tiempo_del_cuadro += delta_tiempo;
    if (tiempo_del_cuadro < duracion_cuadro) return;
    tiempo_del_cuadro = 0.0f;   // Si la computadora va lenta, se salta cuadros en vez de atrasarse
    indice_cuadro = (indice_cuadro + 1) % static_cast<int>(cuadros_de_video.size());
    CargarCuadroDeVideo(indice_cuadro);
}

bool FondoMenu::Dibujar() const {
    const Texture2D* textura = foto ? &foto->Obtener() : (cuadro_actual.id != 0 ? &cuadro_actual : nullptr);
    if (textura == nullptr) return false;

    // Llenar toda la pantalla sin deformar (lo que sobra queda fuera)
    const float escala = std::max(static_cast<float>(pantalla::ancho) / textura->width, static_cast<float>(pantalla::alto) / textura->height);
    const float ancho = textura->width * escala, alto = textura->height * escala;
    DrawTexturePro(*textura, {0, 0, (float)textura->width, (float)textura->height},
                   {(pantalla::ancho - ancho) / 2.0f, (pantalla::alto - alto) / 2.0f, ancho, alto}, {0, 0}, 0.0f, WHITE);
    // Oscurecer para que se lean el titulo y los botones
    DrawRectangleGradientV(0, 0, pantalla::ancho, pantalla::alto, Color{0, 0, 0, 90}, Color{0, 0, 0, 170});
    return true;
}
