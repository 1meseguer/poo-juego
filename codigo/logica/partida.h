#ifndef PARTIDA_H
#define PARTIDA_H

#include <optional>
#include <vector>
#include "logica/campo.h"
#include "logica/marcador.h"
#include "entidades/ficha.h"
#include "entidades/balon.h"
#include "entidades/rebotador.h"

// todas las reglas, no dibuja ni suena nada, solo avisa con eventos
class Partida {
public:
    enum class Fase { Presentacion, Planeando, Moviendo, Gol, Fin };   // presentacion, luego planear y moverse en ciclo hasta gol o fin

    enum class TipoEvento { Golpe, Rebote, Lanzamiento, Gol, Cantidad };   // para que la pantalla ponga los sonidos sin que partida sepa de audio
    struct Evento {
        TipoEvento tipo;
        float intensidad;
    };

    static constexpr int goles_para_ganar = 3;
    static constexpr int jugadas_maximas = 50;   // despues de esto gana el que lleve mas o queda empate
    static constexpr int fichas_por_equipo = 3;
    static constexpr float tiempo_turno = 25.0f;
    static constexpr float tiempo_gol = 5.0f;   // lo que dura el letrero de gol antes del saque
    static constexpr float tiempo_presentacion = 2.5f;

    Partida();   // constructor arma campo marcador balon y rebotadores, deja todo listo para el saque

    void Actualizar(float delta_tiempo);

    bool PlanearTiro(int indice_ficha, Vector2 impulso);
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
    int Ganador() const;
    float TiempoRestante() const { return tiempo_restante; }
    int NumeroTurno() const { return numero_turno; }

    const std::optional<Vector2>& TiroPlaneado(int indice_ficha) const { return tiros_planeados[indice_ficha]; }
    int TirosPlaneadosDelTurno() const;

    std::vector<const Entidad*> Entidades() const;   // todo junto como entidad para que la vista lo dibuje en un solo for

    std::vector<Evento> TomarEventos();   // los regresa y los borra, se llama una vez por frame

private:
    void ColocarSaque(int equipo_que_saca);
    void PasoFisica(float delta_tiempo);
    void TerminarMovimiento();
    void RegistrarEvento(TipoEvento tipo, float intensidad);
    void RebotarEn(Rebotador& rebotador, Entidad& entidad);

    Campo campo;
    Marcador marcador;
    std::vector<Ficha> fichas;
    std::vector<std::optional<Vector2>> tiros_planeados;   // uno por ficha, vacio si esa ficha no tira
    Balon balon;
    std::vector<Rebotador> rebotadores;

    Fase fase = Fase::Presentacion;
    int turno = 0;
    int equipo_que_empieza_jugada = 0;
    int ultimo_goleador = -1;
    bool toco_el_balon[2]{};   // quien toco el balon en esta jugada, sirve para el autogol
    bool ultimo_gol_fue_autogol = false;
    int jugadas_terminadas = 0;
    int numero_turno = 1;
    float tiempo_restante = tiempo_presentacion;
    float tiempo_moviendo = 0.0f;
    float intensidad_eventos[static_cast<int>(TipoEvento::Cantidad)]{};   // se guarda el mas fuerte de cada tipo, si no suenan 20 golpes en un frame
};

#endif
