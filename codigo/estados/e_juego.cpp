#include "estados/e_juego.h"
#include "nucleo/juego.h"
#include "estados/e_menu.h"
#include "vista/partido.h"
#include "raylib.h"

EstadoJuego::EstadoJuego(Juego &juego) 
: Estado(juego), ficha({campo.area.x + campo.area.width / 2.0f, campo.area.y + campo.area.height / 2.0f}, 0) {}

Vector2 EstadoJuego::Centro() const {
    return {campo.area.x + campo.area.width / 2.0f,
            campo.area.y + campo.area.height / 2.0f};
}

void EstadoJuego::Actualizar(float dt) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        juego.CambiarEstado<EstadoMenu>();
        return;
    }
    if (IsKeyPressed(KEY_R)) ficha.Colocar(Centro());

    auto tiro = apuntar.Actualizar(
        ficha, 
        GetMousePosition(), 
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT), 
        IsMouseButtonReleased(MOUSE_BUTTON_LEFT));
    if (tiro) ficha.Impulso(*tiro);

    ficha.Mover(dt);
}

void EstadoJuego::Dibujar() {
    vista::DibujarCampo(campo);
    vista::DibujarEntidad(ficha);
    vista::DibujarPunteria(apuntar, ficha);
    DrawText("ESPACIO: empujar  R: reiniciar    ESC: Menu", 10, 10, 20, BLACK);
}