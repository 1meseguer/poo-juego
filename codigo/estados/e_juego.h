#ifndef E_JUEGO_H
#define E_JUEGO_H

#include <memory>
#include <string>
#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "logica/partida.h"
#include "control/controlador.h"
#include "vista/recursos.h"

// la pantalla del partido, junta la partida con los controladores y la vista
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

    Partida partida;   // composicion, la partida vive y muere con esta pantalla
    Recursos recursos;
    std::unique_ptr<Controlador> controladores[2];   // punteros a la base para usarlos por polimorfismo, el unique_ptr los borra solo
    MenuVertical menu_pausa;
    bool en_pausa = false;
    static constexpr float duracion_letrero_turno = 3.0f;
    bool tapando_pantalla = false;
    bool ya_vio_pantalla_completa[2]{false, false};   // la pantalla con boton sale solo la primera vez de cada quien, luego nomas el letrero
    float tiempo_letrero_turno = 0.0f;
    int turno_ya_avisado = -1;   // para avisar una sola vez por turno
    float tiempo = 0.0f;
};

#endif
