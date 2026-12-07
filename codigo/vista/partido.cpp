#include "vista/partido.h"
#include "vista/botones.h"
#include "vista/texto.h"
#include "nucleo/pantalla.h"
#include "logica/apuntar.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace {
// Que tan grande se dibuja cada imagen respecto al circulo de choque.
// El totopo es un triangulo: se agranda para que sus lados queden cerca del circulo.
float FactorDeTamano(const char* nombre_sprite) {
    if (std::strcmp(nombre_sprite, "balon") == 0) return 1.09f;
    if (std::strcmp(nombre_sprite, "rebotador") == 0) return 1.05f;
    return 1.18f;
}

void DibujarRed(Rectangle red, bool es_izquierda) {
    DrawRectangleRec(red, Color{20, 20, 20, 110});
    for (float x = red.x; x <= red.x + red.width; x += 10) DrawLineEx({x, red.y}, {x, red.y + red.height}, 1, Color{255, 255, 255, 70});
    for (float y = red.y; y <= red.y + red.height; y += 10) DrawLineEx({red.x, y}, {red.x + red.width, y}, 1, Color{255, 255, 255, 70});
    const float frente = es_izquierda ? red.x + red.width : red.x;
    const float fondo = es_izquierda ? red.x : red.x + red.width;
    DrawLineEx({fondo, red.y}, {fondo, red.y + red.height}, 4, RAYWHITE);
    DrawLineEx({fondo, red.y}, {frente, red.y}, 4, RAYWHITE);
    DrawLineEx({fondo, red.y + red.height}, {frente, red.y + red.height}, 4, RAYWHITE);
    DrawCircleV({frente, red.y}, 6, RAYWHITE);
    DrawCircleV({frente, red.y + red.height}, 6, RAYWHITE);
}

// Flecha cuya punta queda a (potencia x arrastre_maximo) del centro de la ficha.
// Con el mouse, la potencia sale de esa misma distancia, asi la punta cae justo en el mouse.
void DibujarFlecha(const Ficha& ficha, Vector2 direccion, float potencia, float opacidad) {
    potencia = Clamp(potencia, 0.0f, 1.0f);
    const Color color_potencia = (potencia < 0.5f) ? ColorLerp(GREEN, YELLOW, potencia * 2.0f) : ColorLerp(YELLOW, RED, (potencia - 0.5f) * 2.0f);
    const Color color = Fade(color_potencia, opacidad);
    const float largo_punta = 18.0f;
    const float distancia_punta = potencia * Apuntar::arrastre_maximo;
    const Vector2 punta = Vector2Add(ficha.Posicion(), Vector2Scale(direccion, distancia_punta));
    const Vector2 base_punta = Vector2Add(ficha.Posicion(), Vector2Scale(direccion, distancia_punta - largo_punta));
    const Vector2 inicio = Vector2Add(ficha.Posicion(), Vector2Scale(direccion, ficha.Radio() + 4));
    const Vector2 perpendicular = Vector2Scale({-direccion.y, direccion.x}, 11);

    if (distancia_punta - largo_punta > ficha.Radio() + 4) {   // El cuerpo solo si cabe fuera de la ficha
        DrawLineEx(inicio, base_punta, 8, Fade(BLACK, 0.35f * opacidad));
        DrawLineEx(inicio, base_punta, 6, color);
    }
    // Se dibuja en los dos sentidos para que se vea sin importar hacia donde apunte
    DrawTriangle(punta, Vector2Subtract(base_punta, perpendicular), Vector2Add(base_punta, perpendicular), color);
    DrawTriangle(punta, Vector2Add(base_punta, perpendicular), Vector2Subtract(base_punta, perpendicular), color);
}

// Franja en medio de la pantalla que se abre rapido (letreros de inicio y gol)
void DibujarFranja(float progreso, Color color) {
    const float alto = 140.0f * std::fmin(1.0f, progreso * 6.0f);
    DrawRectangle(0, static_cast<int>(pantalla::alto / 2.0f - alto / 2), pantalla::ancho, static_cast<int>(alto), Fade(color, 0.85f));
}
}

namespace vista {

void DibujarCampo(const Campo& campo, const Recursos& recursos) {
    const Rectangle area = campo.area;
    DrawRectangleRounded({area.x - 18, area.y - 18, area.width + 36, area.height + 36}, 0.06f, 8, BLACK);   // Borde

    if (const Texture2D* cancha = recursos.Textura("cancha")) {
        DrawTexturePro(*cancha, {0, 0, (float)cancha->width, (float)cancha->height}, area, {0, 0}, 0.0f, WHITE);
    } else {
        for (int franja = 0; franja < 10; ++franja)   // Respaldo: pasto a rayas
            DrawRectangleRec({area.x + franja * area.width / 10, area.y, area.width / 10 + 1, area.height},
                             (franja % 2) ? Color{66, 154, 70, 255} : Color{58, 140, 62, 255});
    }

    DibujarRed(campo.Porteria(0), true);
    DibujarRed(campo.Porteria(1), false);
    // Linea de gol del color del equipo que defiende cada porteria
    DrawLineEx({campo.Izquierda(), campo.PosteDeArriba()}, {campo.Izquierda(), campo.PosteDeAbajo()}, 4, Fade(rojo_equipo, 0.8f));
    DrawLineEx({campo.Derecha(), campo.PosteDeArriba()}, {campo.Derecha(), campo.PosteDeAbajo()}, 4, Fade(azul_equipo, 0.8f));
}

void DibujarEntidad(const Entidad& entidad, const Recursos& recursos) {
    const Vector2 posicion = entidad.Posicion();
    const float radio = entidad.Radio();
    DrawEllipse(static_cast<int>(posicion.x + 4), static_cast<int>(posicion.y + radio * 0.75f), radio * 0.9f, radio * 0.35f, Color{0, 0, 0, 70});

    // Polimorfismo: cada entidad dice que imagen y que color de respaldo usa
    if (const Texture2D* imagen = recursos.Textura(entidad.NombreSprite())) {
        const float tamano = 2.0f * radio * FactorDeTamano(entidad.NombreSprite()) * entidad.EscalaDeDibujo();
        DrawTexturePro(*imagen, {0, 0, (float)imagen->width, (float)imagen->height},
                       {posicion.x, posicion.y, tamano, tamano}, {tamano / 2.0f, tamano / 2.0f}, entidad.Angulo(), WHITE);
    } else {
        DrawCircleV(posicion, radio * entidad.EscalaDeDibujo(), entidad.ColorBase());
        DrawCircleLinesV(posicion, radio, RAYWHITE);
    }
}

void DibujarEstela(const Balon& balon) {
    if (balon.Quieto()) return;
    const Vector2* estela = balon.Estela();
    for (int indice = Balon::largo_estela - 1; indice > 0; --indice) {
        const float cercania = 1.0f - static_cast<float>(indice) / Balon::largo_estela;   // 1 = la mas reciente
        DrawCircleV(estela[indice], balon.Radio() * (0.4f + 0.5f * cercania), Fade(RAYWHITE, 0.25f * cercania));
    }
}

void DibujarResaltado(const Partida& partida, const Punteria& punteria, float tiempo) {
    if (partida.GetFase() != Partida::Fase::Planeando) return;
    const float pulso = 0.5f + 0.5f * std::sin(tiempo * 6.0f);
    const std::vector<Ficha>& fichas = partida.Fichas();

    for (int indice = 0; indice < static_cast<int>(fichas.size()); ++indice) {
        if (fichas[indice].Equipo() != partida.Turno()) continue;
        const Vector2 posicion = fichas[indice].Posicion();
        const float radio = fichas[indice].Radio();
        if (punteria.activa && indice == punteria.indice_ficha) {
            DrawCircleV(posicion, radio + 10 + 3 * pulso, Fade(YELLOW, 0.25f));
            DrawRing(posicion, radio + 7, radio + 11, 0, 360, 40, YELLOW);
        } else {
            DrawRing(posicion, radio + 5, radio + 8, 0, 360, 40, Fade(ColorEquipo(partida.Turno()), 0.4f + 0.4f * pulso));
        }
    }
}

void DibujarTirosPlaneados(const Partida& partida) {
    if (partida.GetFase() != Partida::Fase::Planeando) return;
    const std::vector<Ficha>& fichas = partida.Fichas();
    // Solo se ven los del equipo en turno, para no darle ventaja al rival
    for (int indice = 0; indice < static_cast<int>(fichas.size()); ++indice) {
        const std::optional<Vector2>& tiro = partida.TiroPlaneado(indice);
        if (!tiro || fichas[indice].Equipo() != partida.Turno()) continue;
        const float largo = Vector2Length(*tiro);
        if (largo > 0.001f) DibujarFlecha(fichas[indice], Vector2Scale(*tiro, 1.0f / largo), largo / Apuntar::impulso_maximo, 0.65f);
    }
}

void DibujarPunteria(const Partida& partida, const Punteria& punteria) {
    if (!punteria.activa || punteria.indice_ficha < 0 || punteria.indice_ficha >= static_cast<int>(partida.Fichas().size())) return;
    const Ficha& ficha = partida.Fichas()[punteria.indice_ficha];

    // Linea punteada que muestra la direccion
    for (float distancia = ficha.Radio() + 14; distancia < 300; distancia += 16)
        DrawCircleV(Vector2Add(ficha.Posicion(), Vector2Scale(punteria.direccion, distancia)), 2.5f,
                    Fade(RAYWHITE, 0.45f * (1.0f - distancia / 300.0f)));

    DibujarFlecha(ficha, punteria.direccion, punteria.potencia, 1.0f);

    // Barra de potencia debajo de la ficha
    const Rectangle barra = {ficha.Posicion().x - 30, ficha.Posicion().y + ficha.Radio() + 14, 60, 8};
    DrawRectangleRec(barra, Color{0, 0, 0, 150});
    DrawRectangleRec({barra.x, barra.y, barra.width * punteria.potencia, barra.height}, punteria.potencia < 0.5f ? GREEN : RED);
    DrawRectangleLinesEx(barra, 1, RAYWHITE);
}

void DibujarMarcador(const Partida& partida, const Controlador& rojo, const Controlador& azul) {
    const float centro_x = pantalla::ancho / 2.0f;
    const Marcador& marcador = partida.GetMarcador();

    // Nombres y goles
    DrawRectangleRounded({centro_x - 250, 30, 500, 64}, 0.4f, 8, Color{0, 0, 0, 150});
    DrawRectangleRounded({centro_x - 246, 34, 160, 56}, 0.4f, 8, rojo_equipo);
    DrawRectangleRounded({centro_x + 86, 34, 160, 56}, 0.4f, 8, azul_equipo);
    TextoAjustado(rojo.Nombre(), centro_x - 166, 62, 26, 148, RAYWHITE);
    TextoAjustado(azul.Nombre(), centro_x + 166, 62, 26, 148, RAYWHITE);
    TextoCentrado(TextFormat("%d", marcador.Goles(0)), centro_x - 45, 42, 44, RAYWHITE);
    TextoCentrado(TextFormat("%d", marcador.Goles(1)), centro_x + 45, 42, 44, RAYWHITE);
    DrawRectangle(static_cast<int>(centro_x - 10), 60, 20, 5, RAYWHITE);   // Guion entre los goles

    const int jugada_actual = std::min(partida.JugadasTerminadas() + 1, Partida::jugadas_maximas);
    TextoCentrado(TextFormat("JUGADA %d DE %d", jugada_actual, Partida::jugadas_maximas), centro_x, 100, 14, Fade(RAYWHITE, 0.7f));

    // De quien es el turno, cuantos tiros lleva y cuanto tiempo le queda
    if (partida.GetFase() != Partida::Fase::Planeando) return;
    const int equipo = partida.Turno();
    const Controlador& en_turno = (equipo == 0) ? rojo : azul;
    const float x = centro_x + ((equipo == 0) ? -420.0f : 420.0f);
    TextoAjustado(TextFormat("TURNO DE %s", en_turno.Nombre()), x, 48, 22, 250, ColorEquipo(equipo));
    TextoCentrado(TextFormat("TIROS %d DE %d", partida.TirosPlaneadosDelTurno(), Partida::fichas_por_equipo), x, 62, 14, RAYWHITE);
    const float tiempo_que_queda = partida.TiempoRestante() / Partida::tiempo_turno;
    const Rectangle reloj = {x - 90, 82, 180, 8};
    DrawRectangleRec(reloj, Color{255, 255, 255, 40});
    DrawRectangleRec({reloj.x, reloj.y, reloj.width * tiempo_que_queda, reloj.height}, tiempo_que_queda < 0.25f ? RED : ColorEquipo(equipo));
}

void DibujarLetreroInicio(const Partida& partida) {
    if (partida.GetFase() != Partida::Fase::Presentacion) return;
    const float progreso = 1.0f - partida.TiempoRestante() / Partida::tiempo_presentacion;   // De 0 a 1
    DibujarFranja(progreso, Color{30, 20, 40, 255});
    if (progreso < 0.08f) return;
    const float centro_x = pantalla::ancho / 2.0f, centro_y = pantalla::alto / 2.0f;
    TextoConSombra("VAMO A DARLE", centro_x, centro_y - 56, 72, amarillo);
    TextoConSombra(TextFormat("PRIMERO QUE ANOTE %d GOLES GANA", Partida::goles_para_ganar), centro_x, centro_y + 22, 28, RAYWHITE);
}

void DibujarLetreroTurno(float progreso, int equipo, const char* nombre_en_turno, const char* nombre_rival) {
    DibujarFranja(progreso, ColorEquipo(equipo));
    if (progreso < 0.08f) return;
    const float centro_x = pantalla::ancho / 2.0f, centro_y = pantalla::alto / 2.0f;
    const char* titulo = TextFormat("TURNO DE %s", nombre_en_turno);
    TextoConSombra(titulo, centro_x, centro_y - 56, TamanoQueCabe(titulo, 64, pantalla::ancho - 60), RAYWHITE);
    TextoConSombra(TextFormat("VOLTEA O TAPATE LOS OJOS %s", nombre_rival), centro_x, centro_y + 22, 28, RAYWHITE);
}

void DibujarLetreroGol(const Partida& partida, const Controlador& rojo, const Controlador& azul) {
    if (partida.GetFase() != Partida::Fase::Gol) return;
    const float progreso = 1.0f - partida.TiempoRestante() / Partida::tiempo_gol;   // De 0 a 1
    const int equipo = partida.UltimoGoleador();
    DibujarFranja(progreso, ColorEquipo(equipo));
    if (progreso < 0.08f) return;

    const float centro_x = pantalla::ancho / 2.0f, centro_y = pantalla::alto / 2.0f;
    const int tamano = 72 + static_cast<int>(8 * std::sin(progreso * 20.0f));   // Late
    const char* nombre = (equipo == 0 ? rojo : azul).Nombre();
    if (partida.UltimoGolFueAutogol()) {
        const char* texto = "TE METISTE AUTOGOL PENDEJO";
        TextoConSombra(texto, centro_x, centro_y - 50, TamanoQueCabe(texto, tamano, pantalla::ancho - 60), RAYWHITE);
        TextoConSombra(TextFormat("GOL PARA %s", nombre), centro_x, centro_y + 22, 28, RAYWHITE);
    } else {
        TextoConSombra("GOOOOL!", centro_x, centro_y - 56, tamano, RAYWHITE);
        TextoConSombra(TextFormat("ANOTA %s", nombre), centro_x, centro_y + 22, 28, RAYWHITE);
    }
}

Rectangle BotonTerminarTurno() {
    return {pantalla::ancho - 230.0f, pantalla::alto - 54.0f, 210.0f, 42.0f};
}

void DibujarBotonTerminarTurno(Color color) {
    const Rectangle boton = BotonTerminarTurno();
    const bool mouse_encima = CheckCollisionPointRec(GetMousePosition(), boton);
    DibujarFondoBoton(boton, mouse_encima ? ColorBrightness(color, 0.25f) : color);
    TextoCentrado("TERMINAR TURNO", boton.x + boton.width / 2, boton.y + 11, 20, RAYWHITE);
}

}
