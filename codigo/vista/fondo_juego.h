#ifndef FONDO_JUEGO_H
#define FONDO_JUEGO_H

#include <memory>
#include "vista/textura_cargada.h"

class FondoJuego {
public:
    static void Cargar();
    static void Descargar();
    static void Dibujar(float tiempo, bool usar_foto = true);

private:
    static constexpr int cantidad_colores = 5;
    static Image CrearBanderin(Color color);

    static std::unique_ptr<TexturaCargada> foto;
    static std::unique_ptr<TexturaCargada> banderines[cantidad_colores];
};

#endif
