#ifndef FISICA_H
#define FISICA_H

#include "entidades/entidad.h"
#include "logica/campo.h"

namespace fisica {
float ColisionEntidades(Entidad& primera, Entidad& segunda, float restitucion);   // esta funcion regresa que tan fuerte fue el choque, 0 si no chocaron

float ColisionBordes(Entidad& entidad, const Campo& campo, bool puede_entrar_a_porteria);   

int DetectarGol(const Entidad& balon, const Campo& campo);   
}

#endif
