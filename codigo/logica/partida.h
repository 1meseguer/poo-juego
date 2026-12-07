#ifndef PARTIDA_H
#define PARTIDA_H

#include <optional>
#include <vector>
#include "logica/campo.h"
#include "logica/marcador.h"
#include "entidades/ficha.h"
#include "entidades/balon.h"
#include "entidades/rebotador.h"

// Reglas del partido, sin teclado, mouse ni dibujo.
// Cada jugada: un equipo planea sus tiros, luego el otro, y al final
// todas las fichas con tiro planeado se mueven al mismo tiempo.
class Partida {
public:
    enum class Fase { Presentacion, Planeando, Moviendo, Gol, Fin };

    // Cosas que pasaron y que EstadoJuego convierte en sonido.
    // La logica no sabe nada de audio: solo avisa.
    enum class TipoEvento { Golpe, Rebote, Lanzamiento, Gol, Cantidad };
    struct Evento {
        TipoEvento tipo;
        float intensidad;   // Rapidez del impacto en pixeles por segundo
    };

    static constexpr int goles_para_ganar = 3;
    static constexpr int jugadas_maximas = 50;          // Al llegar, gana quien tenga mas goles (o empate)
    static constexpr int fichas_por_equipo = 3;
    static constexpr float tiempo_turno = 25.0f;        // Segundos para planear
    static constexpr float tiempo_gol = 2.2f;           // Duracion del letrero de gol
    static constexpr float tiempo_presentacion = 2.5f;  // Duracion del letrero de inicio

    Partida();

    void Actualizar(float delta_tiempo);

    // Guarda (o reemplaza) el tiro de una ficha del equipo en turno.
    bool PlanearTiro(int indice_ficha, Vector2 impulso);
    // El equipo en turno termina de planear. Si ya planearon los dos, todo se mueve.
    void TerminarTurno();

    const Campo& GetCampo() const { return campo; }
    const std::vector<Ficha>& Fichas() const { return fichas; }
    const Balon& GetBalon() const { return balon; }
    const Marcador& GetMarcador() const { return marcador; }
    Fase GetFase() const { return fase; }
    int Turno() const { return turno; }
    int UltimoGoleador() const { return ultimo_goleador; }
    bool UltimoGolFueAutogol() const { return ultimo_gol_fue_autogol; }
    int JugadasTerminadas() const { return jugadas_terminadas; }
    int Ganador() const;                                   // -1 = empate
    float TiempoRestante() const { return tiempo_restante; }  // Del turno, del gol o de la presentacion
    int NumeroTurno() const { return numero_turno; }      // Sube cada vez que cambia el turno

    const std::optional<Vector2>& TiroPlaneado(int indice_ficha) const { return tiros_planeados[indice_ficha]; }
    int TirosPlaneadosDelTurno() const;

    std::vector<const Entidad*> Entidades() const;

    std::vector<Evento> TomarEventos();   // Devuelve los eventos desde la ultima llamada y los borra

private:
    void ColocarSaque(int equipo_que_saca);
    void PasoFisica(float delta_tiempo);
    void TerminarMovimiento();
    void RegistrarEvento(TipoEvento tipo, float intensidad);
    void RebotarEn(Rebotador& rebotador, Entidad& entidad);

    Campo campo;
    Marcador marcador;
    std::vector<Ficha> fichas;
    std::vector<std::optional<Vector2>> tiros_planeados;  // Uno por ficha
    Balon balon;
    std::vector<Rebotador> rebotadores;   // Uno en cada esquina

    Fase fase = Fase::Presentacion;
    int turno = 0;
    int equipo_que_empieza_jugada = 0;
    int ultimo_goleador = -1;
    bool toco_el_balon[2]{};             // Que equipos tocaron el balon en esta jugada (para autogoles)
    bool ultimo_gol_fue_autogol = false;
    int jugadas_terminadas = 0;
    int numero_turno = 1;
    float tiempo_restante = tiempo_presentacion;
    float tiempo_moviendo = 0.0f;
    float intensidad_eventos[static_cast<int>(TipoEvento::Cantidad)]{};  // La mas fuerte de cada tipo
};

#endif
