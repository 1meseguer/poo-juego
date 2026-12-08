#include "control/controlador.h"

std::vector<int> Controlador::MisFichas(const Partida& partida) const {   // regresa indices, no copias, para poder planear con planeartiro
    std::vector<int> indices;
    const std::vector<Ficha>& fichas = partida.Fichas();
    for (int indice = 0; indice < static_cast<int>(fichas.size()); ++indice)
        if (fichas[indice].Equipo() == equipo) indices.push_back(indice);
    return indices;
}
