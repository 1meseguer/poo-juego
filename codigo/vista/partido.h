#ifndef PARTIDO_H
#define PARTIDO_H

#include "logica/campo.h"
#include "logica/apuntar.h"
#include "entidades/entidad.h"

namespace vista {
void DibujarCampo(const Campo& campo);
void DibujarEntidad(const Entidad& ent);
void DibujarPunteria(const Apuntar& punteria, const Entidad& ent);
}

#endif