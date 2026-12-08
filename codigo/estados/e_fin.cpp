#include "estados/e_fin.h"
#include "estados/e_juego.h"
#include "estados/e_menu.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "vista/botones.h"
#include "vista/fondo_juego.h"
#include "vista/texto.h"
#include "raymath.h"
#include <cmath>

namespace {
enum Boton { Revancha, IrAlMenu, CantidadBotones };

float Aleatorio(int minimo, int maximo) { return static_cast<float>(GetRandomValue(minimo, maximo)); }
}

EstadoFin::EstadoFin(Juego& juego, int ganador, int goles_rojo, int goles_azul,
                     std::string nombre_rojo, std::string nombre_azul)
    : Estado(juego), ganador(ganador), goles{goles_rojo, goles_azul},
      nombres{nombre_rojo, nombre_azul}, botones(CantidadBotones, 540.0f) {
    const Color color_principal = vista::ColorEquipo(ganador < 0 ? 0 : ganador);
    const Color colores[] = {color_principal, YELLOW, RAYWHITE, ORANGE, color_principal};
    for (PapelitoConfeti& papelito : confeti) {
        papelito.posicion = {Aleatorio(0, pantalla::ancho), Aleatorio(-700, -10)};   // arrancan arriba de la pantalla con velocidad al azar, casi todo hacia abajo
        papelito.velocidad = {Aleatorio(-40, 40), Aleatorio(90, 220)};
        papelito.color = colores[GetRandomValue(0, 4)];
        papelito.angulo = Aleatorio(0, 360);
    }
}

void EstadoFin::Actualizar(float delta_tiempo) {
    tiempo += delta_tiempo;
    for (PapelitoConfeti& papelito : confeti) {
        papelito.posicion = Vector2Add(papelito.posicion, Vector2Scale(papelito.velocidad, delta_tiempo));   // velocidad constante, sin gravedad, posicion += velocidad * dt y ya
        papelito.angulo += 180.0f * delta_tiempo;
        if (papelito.posicion.y > pantalla::alto + 10) papelito.posicion.y = -10;   // al salir por abajo lo regreso arriba, asi nunca se acaba
    }

    const int activado = botones.Actualizar(juego.GetAudio());
    if (activado == Revancha) juego.CambiarEstado<EstadoJuego>(nombres[0], nombres[1]);   // mismos nombres, partida nueva desde cero
    if (activado == IrAlMenu || IsKeyPressed(KEY_ESCAPE)) juego.CambiarEstado<EstadoMenu>();
}

void EstadoFin::DibujarTotopo(int equipo, float x, float desfase) const {
    const float y = 250 - std::fabs(std::sin(tiempo * 3.0f + desfase)) * 30.0f;   // brinquito con el valor absoluto del seno
    const Texture2D* imagen = recursos.Textura(equipo == 0 ? "totopo_rojo" : "totopo_azul");
    if (imagen == nullptr) { DrawCircleV({x, y}, 80, vista::ColorEquipo(equipo)); return; }
    const float tamano = 200.0f;
    DrawTexturePro(*imagen, {0, 0, (float)imagen->width, (float)imagen->height}, {x, y, tamano, tamano},
                   {tamano / 2, tamano / 2}, std::sin(tiempo * 2.0f + desfase) * 8.0f, WHITE);
}

void EstadoFin::Dibujar() {
    const float centro_x = pantalla::ancho / 2.0f;
    FondoJuego::Dibujar(tiempo);
    for (const PapelitoConfeti& papelito : confeti)
        DrawRectanglePro({papelito.posicion.x, papelito.posicion.y, 10, 5}, {5, 2.5f}, papelito.angulo, papelito.color);

    vista::TextoConSombra("FIN DEL PARTIDO", centro_x, 60, 40, RAYWHITE);

    const bool empate = ganador < 0;
    if (empate) { DibujarTotopo(0, centro_x - 130, 0.0f); DibujarTotopo(1, centro_x + 130, 1.5f); }
    else DibujarTotopo(ganador, centro_x, 0.0f);

    const char* resultado = empate ? "EMPATE" : TextFormat("GANA %s", nombres[ganador].c_str());
    vista::TextoConSombra(resultado, centro_x, 375, vista::TamanoQueCabe(resultado, 52, 1100), empate ? RAYWHITE : vista::ColorEquipo(ganador));
    vista::TextoConSombra(TextFormat("%d  -  %d", goles[0], goles[1]), centro_x, 440, 64, RAYWHITE);

    botones.Dibujar({"REVANCHA", "IR AL MENU"});
}
