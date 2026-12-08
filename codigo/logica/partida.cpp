#include "logica/partida.h"
#include "logica/fisica.h"
#include "raymath.h"
#include <algorithm>
#include <initializer_list>

namespace {
constexpr int sub_pasos = 4;   // cada frame se parte en 4 para que el balon rapido no atraviese nada
constexpr float tiempo_maximo_movimiento = 8.0f;   // por si algo se queda rodando eterno
}

Partida::Partida() : marcador(goles_para_ganar), balon(campo.Centro()) {   // ojo el orden, campo se declara antes que balon en el .h, si no centro sale basura
    const float separacion = Rebotador::radio_rebotador;
    // un rebotador en cada esquina, metido su radio para que no se salga
    for (float x : {campo.Izquierda() + separacion, campo.Derecha() - separacion})
        for (float y : {campo.Arriba() + separacion, campo.Abajo() - separacion})
            rebotadores.emplace_back(Vector2{x, y});

    ColocarSaque(0);
    fase = Fase::Presentacion;   // colocarsaque deja planeando, lo regreso para que salga el letrero
    tiempo_restante = tiempo_presentacion;
}

void Partida::ColocarSaque(int equipo_que_saca) {
    const Vector2 centro = campo.Centro();
    fichas.clear();
    for (int equipo = 0; equipo < 2; ++equipo) {
        const float lado = (equipo == 0) ? -1.0f : 1.0f;
        const float distancia_frente = (equipo == equipo_que_saca) ? 90.0f : 170.0f;   // el que saca queda mas cerca del balon
        fichas.emplace_back(Vector2{centro.x + lado * distancia_frente, centro.y}, equipo);
        fichas.emplace_back(Vector2{centro.x + lado * 300.0f, centro.y - 140.0f}, equipo);
        fichas.emplace_back(Vector2{centro.x + lado * 300.0f, centro.y + 140.0f}, equipo);
    }
    tiros_planeados.assign(fichas.size(), std::nullopt);
    balon.Colocar(centro);
    equipo_que_empieza_jugada = equipo_que_saca;
    turno = equipo_que_saca;
    tiempo_restante = tiempo_turno;
    fase = Fase::Planeando;
}

bool Partida::PlanearTiro(int indice_ficha, Vector2 impulso) {
    if (fase != Fase::Planeando) return false;
    if (indice_ficha < 0 || indice_ficha >= static_cast<int>(fichas.size())) return false;
    if (fichas[indice_ficha].Equipo() != turno) return false;   // que nadie mueva fichas del otro
    tiros_planeados[indice_ficha] = impulso;
    return true;
}

int Partida::TirosPlaneadosDelTurno() const {
    int cantidad = 0;
    for (size_t indice = 0; indice < fichas.size(); ++indice)
        if (fichas[indice].Equipo() == turno && tiros_planeados[indice]) ++cantidad;
    return cantidad;
}

void Partida::TerminarTurno() {
    if (fase != Fase::Planeando) return;

    // el primero solo pasa el turno, hasta que termina el segundo se lanza todo
    if (turno == equipo_que_empieza_jugada) {
        turno = 1 - turno;
        tiempo_restante = tiempo_turno;
        ++numero_turno;
        return;
    }

    for (size_t indice = 0; indice < fichas.size(); ++indice)
        if (tiros_planeados[indice]) {   // aqui salen todos los tiros juntos, cada impulso se suma a la velocidad que traia
            fichas[indice].Impulso(*tiros_planeados[indice]);
            RegistrarEvento(TipoEvento::Lanzamiento, Vector2Length(*tiros_planeados[indice]));
        }
    tiros_planeados.assign(fichas.size(), std::nullopt);
    toco_el_balon[0] = toco_el_balon[1] = false;   // jugada nueva, se borra quien toco
    fase = Fase::Moviendo;
    tiempo_moviendo = 0.0f;
}

void Partida::Actualizar(float delta_tiempo) {
    switch (fase) {
        case Fase::Presentacion:
            tiempo_restante -= delta_tiempo;
            if (tiempo_restante <= 0.0f) { fase = Fase::Planeando; tiempo_restante = tiempo_turno; }
            break;

        case Fase::Planeando:
            tiempo_restante -= delta_tiempo;
            if (tiempo_restante <= 0.0f) TerminarTurno();
            break;

        case Fase::Moviendo: {
            tiempo_moviendo += delta_tiempo;
            for (int paso = 0; paso < sub_pasos && fase == Fase::Moviendo; ++paso) PasoFisica(delta_tiempo / sub_pasos);   // dt chiquito en cada sub paso, si hay gol se corta ahi
            if (fase != Fase::Moviendo) break;

            bool todo_quieto = balon.Quieto();
            for (const Ficha& ficha : fichas) todo_quieto = todo_quieto && ficha.Quieto();
            if (todo_quieto || tiempo_moviendo > tiempo_maximo_movimiento) TerminarMovimiento();   // la jugada acaba cuando todo se detiene
            break;
        }

        case Fase::Gol:
            tiempo_restante -= delta_tiempo;
            for (int paso = 0; paso < sub_pasos; ++paso) PasoFisica(delta_tiempo / sub_pasos);   // en el gol se sigue moviendo para que se vea entrar a la red
            if (tiempo_restante <= 0.0f) {
                if (marcador.AlguienGano() || jugadas_terminadas >= jugadas_maximas) fase = Fase::Fin;
                else ColocarSaque(1 - ultimo_goleador);
            }
            break;

        case Fase::Fin:
            break;
    }
}

void Partida::PasoFisica(float delta_tiempo) {
    // primero todos se mueven con su velocidad y luego se corrigen los choques
    for (Ficha& ficha : fichas) ficha.Actualizar(delta_tiempo);
    balon.Actualizar(delta_tiempo);
    for (Rebotador& rebotador : rebotadores) rebotador.Actualizar(delta_tiempo);

    // dos vueltas porque despegar un par puede encimar otro
    for (int iteracion = 0; iteracion < 2; ++iteracion) {
        for (size_t primera = 0; primera < fichas.size(); ++primera) {
            for (size_t segunda = primera + 1; segunda < fichas.size(); ++segunda)
                RegistrarEvento(TipoEvento::Golpe, fisica::ColisionEntidades(fichas[primera], fichas[segunda], 0.85f));
            const float golpe_al_balon = fisica::ColisionEntidades(fichas[primera], balon, 0.95f);
            if (golpe_al_balon > 0.0f) toco_el_balon[fichas[primera].Equipo()] = true;   // se apunta quien le pego
            RegistrarEvento(TipoEvento::Golpe, golpe_al_balon);
        }
        for (Rebotador& rebotador : rebotadores) {
            for (Ficha& ficha : fichas) RebotarEn(rebotador, ficha);
            RebotarEn(rebotador, balon);
        }
        for (Ficha& ficha : fichas) RegistrarEvento(TipoEvento::Rebote, fisica::ColisionBordes(ficha, campo, false));
        RegistrarEvento(TipoEvento::Rebote, fisica::ColisionBordes(balon, campo, true));
    }

    if (fase == Fase::Moviendo) {
        const int equipo_que_anoto = fisica::DetectarGol(balon, campo);
        if (equipo_que_anoto != -1) {
            marcador.Anotar(equipo_que_anoto);
            ultimo_goleador = equipo_que_anoto;
            ultimo_gol_fue_autogol = toco_el_balon[1 - equipo_que_anoto] && !toco_el_balon[equipo_que_anoto];   // autogol solo si el balon lo toco nada mas el equipo que lo recibio
            RegistrarEvento(TipoEvento::Gol, 1000.0f);
            fase = Fase::Gol;
            tiempo_restante = tiempo_gol;
        }
    }
}

void Partida::TerminarMovimiento() {
    for (Ficha& ficha : fichas) ficha.Detener();   // todo en cero para que la siguiente jugada arranque limpia
    balon.Detener();
    ++jugadas_terminadas;
    if (jugadas_terminadas >= jugadas_maximas) { fase = Fase::Fin; return; }
    equipo_que_empieza_jugada = 1 - equipo_que_empieza_jugada;   // se alterna quien planea primero
    turno = equipo_que_empieza_jugada;
    tiempo_restante = tiempo_turno;
    ++numero_turno;
    fase = Fase::Planeando;
}

int Partida::Ganador() const {   // -1 es empate
    if (marcador.Goles(0) > marcador.Goles(1)) return 0;
    if (marcador.Goles(1) > marcador.Goles(0)) return 1;
    return -1;
}

void Partida::RebotarEn(Rebotador& rebotador, Entidad& entidad) {
    const float impacto = fisica::ColisionEntidades(rebotador, entidad, Rebotador::restitucion);
    if (impacto <= 0.0f) return;
    rebotador.Golpear();
    RegistrarEvento(TipoEvento::Rebote, impacto * 1.5f);
}

std::vector<const Entidad*> Partida::Entidades() const {
    std::vector<const Entidad*> entidades;
    for (const Rebotador& rebotador : rebotadores) entidades.push_back(&rebotador);   // rebotadores primero para que se dibujen abajo
    for (const Ficha& ficha : fichas) entidades.push_back(&ficha);
    entidades.push_back(&balon);
    return entidades;
}

void Partida::RegistrarEvento(TipoEvento tipo, float intensidad) {
    float& actual = intensidad_eventos[static_cast<int>(tipo)];
    actual = std::max(actual, intensidad);
}

std::vector<Partida::Evento> Partida::TomarEventos() {
    std::vector<Evento> eventos;
    for (int tipo = 0; tipo < static_cast<int>(TipoEvento::Cantidad); ++tipo) {
        if (intensidad_eventos[tipo] > 0.0f) eventos.push_back({static_cast<TipoEvento>(tipo), intensidad_eventos[tipo]});
        intensidad_eventos[tipo] = 0.0f;   // se resetea cada frame, si no el sonido se repite
    }
    return eventos;
}
