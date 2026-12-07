#ifndef FISICA_H
#define FISICA_H

#include "entidades/entidad.h"
#include "logica/campo.h"

// Reglas de choque. Reciben Entidad&, asi que sirven igual para
// ficha contra ficha, ficha contra balon o cualquier entidad nueva.
namespace fisica {
// Choque elastico entre dos circulos. Devuelve la rapidez del impacto (0 = no chocaron).
float ColisionEntidades(Entidad& primera, Entidad& segunda, float restitucion);

// Rebote contra las bandas y los postes. Si puede_entrar_a_porteria es true (el balon),
// deja pasar por la boca de la porteria y lo encierra dentro de la red.
float ColisionBordes(Entidad& entidad, const Campo& campo, bool puede_entrar_a_porteria);

// -1 si no hay gol; si lo hay, devuelve el equipo que ANOTO.
int DetectarGol(const Entidad& balon, const Campo& campo);
}

#endif
