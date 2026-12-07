#ifndef FONDO_JUEGO_H
#define FONDO_JUEGO_H

#include <memory>
#include "vista/pixelado.h"

// Fondo de las pantallas de juego: foto opcional (assets/fondo_juego.png)
// y encima el papel picado. Los dos son texturas, asi que respetan el pixelado.
// Juego llama a Cargar() despues de InitWindow y a Descargar() antes de CloseWindow.
class FondoJuego {
public:
    static void Cargar();
    static void Descargar();
    static void Dibujar(float tiempo, bool usar_foto = true);   // En los menus va sin la foto del partido

private:
    static constexpr int cantidad_colores = 5;
    static Image CrearBanderin(Color color);

    static std::unique_ptr<TexturaPixelable> foto;
    static std::unique_ptr<TexturaPixelable> banderines[cantidad_colores];
};

#endif
