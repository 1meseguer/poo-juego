#ifndef FISICA_H
#define FISICA_H

#include "entidades/entidad.h"
#include "logica/campo.h"

namespace fisica {
float ColisionEntidades(Entidad& primera, Entidad& segunda, float restitucion);   // regresa que tan fuerte fue el choque, 0 si no chocaron

float ColisionBordes(Entidad& entidad, const Campo& campo, bool puede_entrar_a_porteria);   // solo el balon puede entrar a la porteria, las fichas rebotan en la linea

int DetectarGol(const Entidad& balon, const Campo& campo);   // regresa el equipo que anoto o -1
}

#endif
