#include "vista/fondo_juego.h"
#include "nucleo/pantalla.h"
#include "nucleo/rutas.h"
#include <algorithm>
#include <cmath>
#include <string>

std::unique_ptr<TexturaCargada> FondoJuego::foto;
std::unique_ptr<TexturaCargada> FondoJuego::banderines[FondoJuego::cantidad_colores];

namespace {
constexpr int cantidad_banderines = 20;
constexpr float alto_banderin = 30.0f;
}

Image FondoJuego::CrearBanderin(Color color) {   
    const int ancho = 96, alto = 45;
    Image imagen = GenImageColor(ancho, alto, BLANK);
    for (int y = 0; y < alto; ++y) {
        const float mitad = (1.0f - static_cast<float>(y) / alto) * ancho / 2.0f;
        for (int x = 0; x < ancho; ++x)
            if (std::fabs(x - ancho / 2.0f) <= mitad) ImageDrawPixel(&imagen, x, y, color);
    }
    for (int x = 18; x <= 78; x += 15) {
        for (int paso = 0; paso <= 4; ++paso) {
            ImageDrawLine(&imagen, x - 4 + paso, 8 - paso, x + 4 - paso, 8 - paso, BLANK);
            ImageDrawLine(&imagen, x - 4 + paso, 8 + paso, x + 4 - paso, 8 + paso, BLANK);
        }
    }
    ImageDrawCircle(&imagen, ancho / 2, 22, 5, BLANK);   
    return imagen;
}

void FondoJuego::Cargar() {
    const std::string ruta_foto = BuscarAsset("fondo_juego", {".png", ".jpg"});
    if (!ruta_foto.empty()) {
        Image imagen = LoadImage(ruta_foto.c_str());
        if (imagen.data != nullptr) foto = std::make_unique<TexturaCargada>(imagen);
    }

    const Color colores[cantidad_colores] = {{233, 69, 96, 255}, {255, 190, 60, 255}, {80, 200, 120, 255}, {80, 160, 240, 255}, {200, 90, 220, 255}};
    for (int indice = 0; indice < cantidad_colores; ++indice)
        banderines[indice] = std::make_unique<TexturaCargada>(CrearBanderin(colores[indice]));
}

void FondoJuego::Descargar() {
    foto.reset();
    for (std::unique_ptr<TexturaCargada>& banderin : banderines) banderin.reset();
}

void FondoJuego::Dibujar(float tiempo, bool usar_foto) {
    const float ancho_pantalla = static_cast<float>(pantalla::ancho), alto_pantalla = static_cast<float>(pantalla::alto);

    if (foto && usar_foto) {
        const Texture2D& textura = foto->Obtener();
        const float escala = std::max(ancho_pantalla / textura.width, alto_pantalla / textura.height);   
        const float ancho = textura.width * escala, alto = textura.height * escala;
        DrawTexturePro(textura, {0, 0, (float)textura.width, (float)textura.height},
                       {(ancho_pantalla - ancho) / 2, (alto_pantalla - alto) / 2, ancho, alto}, {0, 0}, 0.0f, WHITE);
        DrawRectangle(0, 0, pantalla::ancho, pantalla::alto, Color{0, 0, 0, 100});   // oscurece la foto para que resalte la cancha
    } else {
        DrawRectangleGradientV(0, 0, pantalla::ancho, pantalla::alto, Color{28, 24, 48, 255}, Color{14, 40, 46, 255});
    }

    const float ancho_banderin = ancho_pantalla / cantidad_banderines;
    DrawLineEx({0, 3}, {ancho_pantalla, 3}, 2, Color{60, 40, 30, 255});
    for (int indice = 0; indice < cantidad_banderines; ++indice) {
        if (!banderines[indice % cantidad_colores]) continue;
        const Texture2D& textura = banderines[indice % cantidad_colores]->Obtener();
        const float y = 3 + std::sin(tiempo * 2.0f + indice) * 2.0f;   // se mecen con el seno, el indice desfasa cada uno
        DrawTexturePro(textura, {0, 0, (float)textura.width, (float)textura.height},
                       {indice * ancho_banderin, y, ancho_banderin, alto_banderin}, {0, 0}, 0.0f, WHITE);
    }
}
