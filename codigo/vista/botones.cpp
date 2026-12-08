#include "vista/botones.h"
#include "vista/texto.h"

namespace {
constexpr float grosor_borde = 5.0f;
constexpr float redondez = 0.35f;
}

namespace vista {

void DibujarFondoBoton(Rectangle boton, Color relleno) {
    // el borde negro es el mismo boton mas grande abajo, encima va el relleno metido el grosor del borde
    DrawRectangleRounded(boton, redondez, 8, BLACK);
    const Rectangle adentro = {boton.x + grosor_borde, boton.y + grosor_borde, boton.width - 2 * grosor_borde, boton.height - 2 * grosor_borde};
    DrawRectangleRounded(adentro, redondez, 8, relleno);
}

void DibujarBoton(Rectangle boton, const char* texto, bool seleccionado) {
    DibujarFondoBoton(boton, seleccionado ? amarillo : gris_boton);
    TextoAjustado(texto, boton.x + boton.width / 2, boton.y + boton.height / 2, 26, boton.width - 90,
                  seleccionado ? cafe_oscuro : RAYWHITE);
}

void DibujarFlechasLaterales(Rectangle boton, bool seleccionado) {
    const Color color = seleccionado ? cafe_oscuro : RAYWHITE;
    const float centro_y = boton.y + boton.height / 2, tamano = 10.0f;
    const float izquierda = boton.x + 28, derecha = boton.x + boton.width - 28;
    // los vertices van en sentido contrario al reloj o raylib no pinta el triangulo
    DrawTriangle({izquierda - tamano, centro_y}, {izquierda + tamano * 0.7f, centro_y + tamano}, {izquierda + tamano * 0.7f, centro_y - tamano}, color);
    DrawTriangle({derecha + tamano, centro_y}, {derecha - tamano * 0.7f, centro_y - tamano}, {derecha - tamano * 0.7f, centro_y + tamano}, color);
}

}
