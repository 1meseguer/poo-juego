#ifndef E_FIN_H
#define E_FIN_H

#include <string>
#include "nucleo/estado.h"
#include "estados/menu_vertical.h"
#include "vista/recursos.h"

// Fin del partido: ganador (o empate), marcador final, revancha o menu.
class EstadoFin : public Estado {
public:
    EstadoFin(Juego& juego, int ganador, int goles_rojo, int goles_azul,
              std::string nombre_rojo, std::string nombre_azul);

    void Actualizar(float delta_tiempo) override;
    void Dibujar() override;

private:
    struct PapelitoConfeti {
        Vector2 posicion, velocidad;
        Color color;
        float angulo;
    };
    static constexpr int cantidad_confeti = 140;

    void DibujarTotopo(int equipo, float x, float desfase) const;

    int ganador;   // -1 = empate
    int goles[2];
    std::string nombres[2];
    MenuVertical botones;
    Recursos recursos;
    PapelitoConfeti confeti[cantidad_confeti];
    float tiempo = 0.0f;
};

#endif
