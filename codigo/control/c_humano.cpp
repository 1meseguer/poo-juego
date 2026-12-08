#include "control/c_humano.h"
#include "vista/partido.h"
#include "raymath.h"
#include <utility>

ControladorHumano::ControladorHumano(int equipo, std::string nombre)
    : Controlador(equipo), nombre(std::move(nombre)) {}   // primero arma la base con el equipo, el nombre se mueve para no copiar el string

void ControladorHumano::Pensar(Partida& partida) {
    if (partida.GetFase() != Partida::Fase::Planeando || partida.Turno() != equipo) {   // si no es mi turno suelto todo, si no la flecha se queda pegada
        punteria.activa = false;
        apuntar.Cancelar();
        ficha_agarrada = -1;
        return;
    }

    const Vector2 mouse = GetMousePosition();
    const bool presionado = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    const bool soltado = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    if (IsKeyPressed(KEY_ENTER) || (presionado && CheckCollisionPointRec(mouse, vista::BotonTerminarTurno()))) {
        punteria.activa = false;
        partida.TerminarTurno();   // ojo con el doble enter, por eso e_juego llama primero al que no tiene turno
        return;
    }

    if (presionado && !apuntar.Activo()) {
        ficha_agarrada = -1;
        for (int indice : MisFichas(partida))
            if (CheckCollisionPointCircle(mouse, partida.Fichas()[indice].Posicion(), partida.Fichas()[indice].Radio()))
                ficha_agarrada = indice;   // me quedo con la ficha que tenga el mouse encima
    }
    if (ficha_agarrada < 0) { punteria.activa = false; return; }

    if (auto impulso = apuntar.Actualizar(partida.Fichas()[ficha_agarrada], mouse, presionado, soltado))
        partida.PlanearTiro(ficha_agarrada, *impulso);   // solo se guarda, no se mueve nada hasta que acaben los dos turnos

    punteria.activa = apuntar.Activo();
    if (punteria.activa) {
        const Vector2 arrastre = apuntar.Arrastre();
        punteria.indice_ficha = ficha_agarrada;
        punteria.direccion = (Vector2Length(arrastre) > 0.001f) ? Vector2Normalize(arrastre) : Vector2{1.0f, 0.0f};   // normalizo para que la vista solo tenga que multiplicar por el largo
        punteria.potencia = apuntar.Potencia();
    }
}
