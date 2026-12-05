#include "estados/e_menu.h"
#include "nucleo/juego.h"
#include "estados/e_juego.h"
#include "raylib.h"

namespace {
constexpr const char* el_texto[] = {"Jugar", "Salir"};
constexpr int el_cont = 2; // Pantalla-completa, Volumen, Jugar, Salir

constexpr float el_ancho = 300.0f;
constexpr float el_alto = 50.0f;
constexpr float el_espaciado = 20.0f;
constexpr float el_primerel = 240.0f;

Rectangle ItemRect(int i) {
    float x = (GetScreenWidth() / 2.0f) - (GetScreenWidth() - el_ancho) / 2.0f;
    float y = el_primerel + i * (el_alto + el_espaciado);
    return {x, y, el_ancho, el_alto};
}
}

void EstadoMenu::Activar(int i) {
    switch (i) {
        case 0:
            juego.CambiarEstado<EstadoJuego>();
            break;
        case 1:
            juego.Salir();
            break;
    }
}

void EstadoMenu::Actualizar(float dt) {
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        selecc = (selecc + 1) % el_cont;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        selecc = (selecc - 1 + el_cont) % el_cont;
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        Activar(selecc);
        return;
    }
}

void EstadoMenu::Dibujar() {
    const char* titulo = "Juego";
    int titulo_ancho = MeasureText(titulo, 48);
    DrawText(titulo, (GetScreenWidth()/2.0f) - (GetScreenWidth() - el_ancho)/2.0f, 100, 48, DARKBLUE);

    for (int i = 0; i < el_cont; i++) {
        Rectangle r = ItemRect(i);
        bool selecc_si = (i == selecc);

        DrawRectangleRec(r, selecc_si ? SKYBLUE : DARKGRAY);
        DrawRectangleLinesEx(r, 2, selecc_si ? RED : GRAY);

        int txt_ancho = MeasureText(el_texto[i], 26);
        DrawText(el_texto[i], static_cast<int>(r.x + (r.width - txt_ancho)/2), static_cast<int>(r.y + (r.width - 26)/2), 26, selecc_si ? BLACK : RAYWHITE);
    }
}