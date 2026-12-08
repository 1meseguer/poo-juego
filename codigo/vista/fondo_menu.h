#ifndef FONDO_MENU_H
#define FONDO_MENU_H

#include <memory>
#include <string>
#include <vector>
#include "raylib.h"
#include "vista/textura_cargada.h"

// cada pantalla de menu tiene el suyo, se carga al entrar y se libera al salir
class FondoMenu {
public:
    static constexpr float cuadros_por_segundo = 24.0f;

    FondoMenu();   // busca primero los cuadros del video y si no hay la foto
    ~FondoMenu();   // el destructor suelta la textura del cuadro, la foto se suelta sola por el unique_ptr
    FondoMenu(const FondoMenu&) = delete;   // sin copias, si no se descarga la misma textura dos veces
    FondoMenu& operator=(const FondoMenu&) = delete;

    void Actualizar(float delta_tiempo);
    bool Dibujar() const;   // false si no habia fondo, para que el menu ponga otro

private:
    void CargarCuadroDeVideo(int indice);

    std::unique_ptr<TexturaCargada> foto;
    std::vector<std::string> cuadros_de_video;
    Texture2D cuadro_actual{};
    int indice_cuadro = 0;
    float tiempo_del_cuadro = 0.0f;
};

#endif
