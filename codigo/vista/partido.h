#ifndef PARTIDO_H
#define PARTIDO_H

#include "logica/partida.h"
#include "control/controlador.h"
#include "vista/recursos.h"

// Dibujo del partido. Solo LEE el estado (referencias const), nunca lo cambia.
namespace vista {
void DibujarCampo(const Campo& campo, const Recursos& recursos);
void DibujarEntidad(const Entidad& entidad, const Recursos& recursos);
void DibujarEstela(const Balon& balon);
void DibujarResaltado(const Partida& partida, const Punteria& punteria, float tiempo);   // Aros en las fichas en turno
void DibujarTirosPlaneados(const Partida& partida);
void DibujarPunteria(const Partida& partida, const Punteria& punteria);
void DibujarMarcador(const Partida& partida, const Controlador& rojo, const Controlador& azul);
void DibujarLetreroInicio(const Partida& partida);
// "TURNO DE x / VOLTEA O TAPATE LOS OJOS y". progreso va de 0 a 1
void DibujarLetreroTurno(float progreso, int equipo, const char* nombre_en_turno, const char* nombre_rival);
void DibujarLetreroGol(const Partida& partida, const Controlador& rojo, const Controlador& azul);

Rectangle BotonTerminarTurno();
void DibujarBotonTerminarTurno(Color color);
}

#endif
