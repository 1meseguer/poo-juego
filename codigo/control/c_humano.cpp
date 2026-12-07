#include "control/c_humano.h"
#include "vista/partido.h"
#include "raymath.h"
#include <utility>

ControladorHumano::ControladorHumano(int equipo, std::string nombre)
    : Controlador(equipo), nombre(std::move(nombre)) {}

void ControladorHumano::Pensar(Partida& partida, float /*delta_tiempo*/) {
    if (partida.GetFase() != Partida::Fase::Planeando || partida.Turno() != equipo) {
        punteria.activa = false;
        apuntar.Cancelar();
        ficha_agarrada = -1;
        return;
    }

    const Vector2 mouse = GetMousePosition();
    const bool presionado = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    const bool soltado = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    // Terminar turno con ENTER o con el boton de la pantalla
    if (IsKeyPressed(KEY_ENTER) || (presionado && CheckCollisionPointRec(mouse, vista::BotonTerminarTurno()))) {
        punteria.activa = false;
        partida.TerminarTurno();
        return;
    }

    // Al hacer click, ver cual de mis fichas quedo debajo del mouse
    if (presionado && !apuntar.Activo()) {
        ficha_agarrada = -1;
        for (int indice : MisFichas(partida))
            if (CheckCollisionPointCircle(mouse, partida.Fichas()[indice].Posicion(), partida.Fichas()[indice].Radio()))
                ficha_agarrada = indice;
    }
    if (ficha_agarrada < 0) { punteria.activa = false; return; }

    if (auto impulso = apuntar.Actualizar(partida.Fichas()[ficha_agarrada], mouse, presionado, soltado))
        partida.PlanearTiro(ficha_agarrada, *impulso);

    punteria.activa = apuntar.Activo();
    if (punteria.activa) {
        const Vector2 arrastre = apuntar.Arrastre();
        punteria.indice_ficha = ficha_agarrada;
        punteria.direccion = (Vector2Length(arrastre) > 0.001f) ? Vector2Normalize(arrastre) : Vector2{1.0f, 0.0f};
        punteria.potencia = apuntar.Potencia();
    }
}
