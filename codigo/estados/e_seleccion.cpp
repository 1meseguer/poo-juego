#include "estados/e_seleccion.h"
#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "estados/e_menu.h"
#include "estados/e_juego.h"
#include "vista/botones.h"
#include "vista/texto.h"
#include <cmath>

namespace {
enum Boton { NombreRojo, NombreAzul, Empezar, Volver, CantidadBotones };
constexpr int letras_maximas = 15;
}

// false: aqui W, S, A, D y ESPACIO se usan para escribir, no para moverse
EstadoSeleccion::EstadoSeleccion(Juego& juego) : Estado(juego), botones(CantidadBotones, 250.0f, false) {
    juego.GetAudio().TocarMusicaDeMenu();
}

void EstadoSeleccion::Escribir(std::string& nombre) {
    // GetCharPressed devuelve cada letra escrita en este frame (incluye acentos y ñ)
    for (int letra = GetCharPressed(); letra > 0; letra = GetCharPressed()) {
        if (letra < 32 || letra > 255 || GetCodepointCount(nombre.c_str()) >= letras_maximas) continue;
        int bytes = 0;
        nombre += CodepointToUTF8(letra, &bytes);
    }
    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !nombre.empty()) {
        // Borrar la ultima letra completa (en UTF-8 una letra puede ocupar 2 bytes)
        size_t posicion = nombre.size() - 1;
        while (posicion > 0 && (static_cast<unsigned char>(nombre[posicion]) & 0xC0) == 0x80) --posicion;
        nombre.erase(posicion);
    }
}

void EstadoSeleccion::IniciarPartido() {
    if (nombre_rojo.empty()) nombre_rojo = "JUGADOR 1";
    if (nombre_azul.empty()) nombre_azul = "JUGADOR 2";
    juego.CambiarEstado<EstadoJuego>(nombre_rojo, nombre_azul);
}

void EstadoSeleccion::Actualizar(float delta_tiempo) {
    tiempo += delta_tiempo;
    fondo.Actualizar(delta_tiempo);
    if (IsKeyPressed(KEY_ESCAPE)) { juego.CambiarEstado<EstadoMenu>(); return; }

    // Escribir en el campo seleccionado
    if (botones.Seleccion() == NombreRojo) Escribir(nombre_rojo);
    if (botones.Seleccion() == NombreAzul) Escribir(nombre_azul);
    if (botones.Seleccion() != NombreRojo && botones.Seleccion() != NombreAzul)
        while (GetCharPressed() > 0) {}   // Descartar lo que se escriba fuera de un campo

    const int activado = botones.Actualizar(juego.GetAudio());
    if (activado == NombreRojo || activado == NombreAzul) botones.Seleccionar(activado + 1);   // ENTER pasa al siguiente
    if (activado == Empezar) IniciarPartido();
    if (activado == Volver) juego.CambiarEstado<EstadoMenu>();
}

void EstadoSeleccion::Dibujar() {
    const float centro_x = pantalla::ancho / 2.0f;
    DibujarFondoDeMenu(fondo, tiempo);
    vista::TextoConSombra("NUEVO PARTIDO", centro_x, 90, 56, vista::amarillo);

    botones.Dibujar({"", "", "EMPEZAR", "VOLVER"});

    // Campos de nombre: etiqueta chica arriba y el nombre grande abajo, con cursor parpadeante
    auto DibujarCampo = [&](int boton, const char* etiqueta, const std::string& nombre, Color color_equipo) {
        const Rectangle rectangulo = botones.Boton(boton);
        const bool seleccionado = botones.Seleccion() == boton;
        const Color color_texto = seleccionado ? vista::cafe_oscuro : RAYWHITE;
        const float centro_campo = rectangulo.x + rectangulo.width / 2;
        vista::TextoCentrado(etiqueta, centro_campo, rectangulo.y + 6, 15, Fade(color_texto, 0.75f));
        vista::TextoCentrado(nombre.c_str(), centro_campo, rectangulo.y + 25, 26, color_texto);
        if (seleccionado && std::fmod(tiempo, 1.0f) < 0.5f) {
            const float x_cursor = centro_campo + vista::AnchoTexto(nombre.c_str(), 26) / 2 + 4;
            DrawRectangle(static_cast<int>(x_cursor), static_cast<int>(rectangulo.y + 25), 3, 26, color_texto);
        }
        DrawCircleV({rectangulo.x - 26, rectangulo.y + rectangulo.height / 2}, 12, color_equipo);
    };
    DibujarCampo(NombreRojo, "NOMBRE DEL EQUIPO ROJO", nombre_rojo, vista::ColorEquipo(0));
    DibujarCampo(NombreAzul, "NOMBRE DEL EQUIPO AZUL", nombre_azul, vista::ColorEquipo(1));
}
