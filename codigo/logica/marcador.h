#ifndef MARCADOR_H
#define MARCADOR_H

class Marcador {
public:
    explicit Marcador(int goles_para_ganar) : goles_para_ganar(goles_para_ganar) {}

    void Anotar(int equipo) { if (equipo == 0 || equipo == 1) ++goles[equipo]; }   // el if es por si llega un -1 de no hubo gol

    int Goles(int equipo) const { return goles[equipo]; }
    bool AlguienGano() const { return goles[0] >= goles_para_ganar || goles[1] >= goles_para_ganar; }

private:
    int goles[2]{0, 0};
    int goles_para_ganar;
};

#endif
