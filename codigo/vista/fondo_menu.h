#ifndef FONDO_MENU_H
#define FONDO_MENU_H

#include <memory>
#include <string>
#include <vector>
#include "raylib.h"
#include "vista/pixelado.h"

// Fondo de las pantallas de menu. Usa lo primero que encuentre:
//   1) Video: imagenes numeradas en assets/menu/video/ (frame_0001.jpg, frame_0002.jpg...)
//   2) Foto:  assets/fondo_menu.png (o .jpg)
//   3) Nada:  Dibujar() devuelve false y el menu usa el degradado con papel picado
// El video se lee de una imagen a la vez, asi no se llena la memoria aunque sea largo.
class FondoMenu {
public:
    static constexpr float cuadros_por_segundo = 24.0f;

    FondoMenu();
    ~FondoMenu();
    FondoMenu(const FondoMenu&) = delete;
    FondoMenu& operator=(const FondoMenu&) = delete;

    void Actualizar(float delta_tiempo);
    bool Dibujar() const;

private:
    void CargarCuadroDeVideo(int indice);

    std::unique_ptr<TexturaPixelable> foto;
    std::vector<std::string> cuadros_de_video;   // Rutas de las imagenes del video
    Texture2D cuadro_actual{};
    int indice_cuadro = 0;
    int nivel_pixelado_del_cuadro = 0;
    float tiempo_del_cuadro = 0.0f;
};

#endif
