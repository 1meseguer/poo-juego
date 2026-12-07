#include "vista/botones.h"
#include "vista/pixelado.h"
#include "vista/texto.h"
#include "raymath.h"
#include <cmath>
#include <map>
#include <memory>
#include <string>

namespace {
// Una imagen por cada combinacion de tamano y color que se haya usado
std::map<std::string, std::unique_ptr<TexturaPixelable>> imagenes_de_botones;

Image CrearImagenBoton(int ancho, int alto, Color relleno) {
    Image imagen = GenImageColor(ancho, alto, BLANK);
    const float radio_esquina = 0.35f * std::fmin(ancho, alto) / 2.0f;
    const float grosor_borde = 7.0f;   // 5 px en coordenadas logicas x 1.5
    for (int y = 0; y < alto; ++y)
        for (int x = 0; x < ancho; ++x) {
            // Distancia de este pixel al borde de un rectangulo redondeado
            const float centro_x = Clamp(x + 0.5f, radio_esquina, ancho - radio_esquina);
            const float centro_y = Clamp(y + 0.5f, radio_esquina, alto - radio_esquina);
            const float distancia = std::hypot(x + 0.5f - centro_x, y + 0.5f - centro_y);
            if (distancia > radio_esquina) continue;
            ImageDrawPixel(&imagen, x, y, (radio_esquina - distancia < grosor_borde) ? BLACK : relleno);
        }
    return imagen;
}
}

namespace vista {

void DibujarFondoBoton(Rectangle boton, Color relleno) {
    const int ancho = static_cast<int>(boton.width * 1.5f), alto = static_cast<int>(boton.height * 1.5f);
    const std::string clave = TextFormat("%dx%d %d %d %d %d", ancho, alto, relleno.r, relleno.g, relleno.b, relleno.a);
    std::unique_ptr<TexturaPixelable>& imagen = imagenes_de_botones[clave];
    if (!imagen) imagen = std::make_unique<TexturaPixelable>(CrearImagenBoton(ancho, alto, relleno));
    const Texture2D& textura = imagen->Obtener();
    DrawTexturePro(textura, {0, 0, (float)textura.width, (float)textura.height}, boton, {0, 0}, 0.0f, WHITE);
}

void DibujarBoton(Rectangle boton, const char* texto, bool seleccionado) {
    DibujarFondoBoton(boton, seleccionado ? amarillo : gris_boton);
    // Margen de 90 px para que el texto no choque con las flechas laterales
    TextoAjustado(texto, boton.x + boton.width / 2, boton.y + boton.height / 2, 26, boton.width - 90,
                  seleccionado ? cafe_oscuro : RAYWHITE);
}

void DibujarFlechasLaterales(Rectangle boton, bool seleccionado) {
    const Color color = seleccionado ? cafe_oscuro : RAYWHITE;
    const float centro_y = boton.y + boton.height / 2, tamano = 10.0f;
    const float izquierda = boton.x + 28, derecha = boton.x + boton.width - 28;
    DrawTriangle({izquierda - tamano, centro_y}, {izquierda + tamano * 0.7f, centro_y + tamano}, {izquierda + tamano * 0.7f, centro_y - tamano}, color);
    DrawTriangle({derecha + tamano, centro_y}, {derecha - tamano * 0.7f, centro_y - tamano}, {derecha - tamano * 0.7f, centro_y + tamano}, color);
}

void DescargarBotones() { imagenes_de_botones.clear(); }

}
