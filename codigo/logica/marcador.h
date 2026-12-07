#ifndef MARCADOR_H
#define MARCADOR_H

// Goles de cada equipo. Nadie puede escribirlos "a mano": solo anotar o reiniciar.
class Marcador {
public:
    explicit Marcador(int goles_para_ganar) : goles_para_ganar(goles_para_ganar) {}

    void Anotar(int equipo) { if (equipo == 0 || equipo == 1) ++goles[equipo]; }
    void Reiniciar() { goles[0] = goles[1] = 0; }

    int Goles(int equipo) const { return goles[equipo]; }
    int GolesParaGanar() const { return goles_para_ganar; }
    bool AlguienGano() const { return goles[0] >= goles_para_ganar || goles[1] >= goles_para_ganar; }

private:
    int goles[2]{0, 0};
    int goles_para_ganar;
};

#endif
