#ifndef FONDO_MENU_H
#define FONDO_MENU_H

#include <memory>
#include <string>
#include <vector>
#include "raylib.h"
#include "vista/textura_cargada.h"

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

    std::unique_ptr<TexturaCargada> foto;
    std::vector<std::string> cuadros_de_video;
    Texture2D cuadro_actual{};
    int indice_cuadro = 0;
    float tiempo_del_cuadro = 0.0f;
};

#endif
