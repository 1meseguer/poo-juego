#include "nucleo/juego.h"
#include "raylib.h"

Juego::Juego(int ancho, int alto, const char* titulo) {
    InitWindow(ancho, alto, titulo);
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
}

Juego::~Juego() {
    e_actual.reset();
    e_siguiente.reset();
    CloseWindow();
}

void Juego::Ejecucion() {
    while (ejecutandose && !WindowShouldClose()) {
        if (e_siguiente) {
            e_actual = std::move(e_siguiente);
        }
        if (!e_actual) break;

        e_actual->Actualizar(GetFrameTime());

        BeginDrawing();
        ClearBackground(RAYWHITE);
        e_actual->Dibujar();
        EndDrawing();
    }
}