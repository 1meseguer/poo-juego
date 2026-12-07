#ifndef E_JUEGO_H
#define E_JUEGO_H

#include <memory>
#include <string>
#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "logica/partida.h"
#include "control/controlador.h"
#include "vista/recursos.h"

// El partido 1 contra 1: une la Partida (reglas), los dos jugadores (quien planea
// los tiros), la vista (dibujo) y el audio. Tambien tiene la pausa.
class EstadoJuego : public Estado {
public:
    EstadoJuego(Juego& juego, std::string nombre_rojo, std::string nombre_azul);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    enum OpcionPausa { Continuar, VolumenMusica, VolumenEfectos, IrAlMenu, CantidadOpciones };

    void ActualizarPausa();
    void DibujarPausa() const;
    void DibujarPantallaTapada() const;
    void ReproducirSonidos();
    static Rectangle BotonListo();

    Partida partida;
    Recursos recursos;
    std::unique_ptr<Controlador> controladores[2];   // [0] rojo, [1] azul
    MenuVertical menu_pausa;
    bool en_pausa = false;
    // Antes de cada turno: la primera vez de cada jugador sale la pantalla completa con boton;
    // las siguientes, solo un letrero de 3 segundos que se quita solo.
    static constexpr float duracion_letrero_turno = 3.0f;
    bool tapando_pantalla = false;
    bool ya_vio_pantalla_completa[2]{false, false};
    float tiempo_letrero_turno = 0.0f;
    int turno_ya_avisado = -1;
    float tiempo = 0.0f;
};

#endif
