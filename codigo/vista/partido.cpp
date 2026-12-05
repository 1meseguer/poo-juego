#include "vista/partido.h"
#include "raymath.h"

namespace vista {
void DibujarCampo(const Campo& campo) {
    const Rectangle campo_area = campo.area;
    const float campo_x = campo_area.x + campo_area.width / 2.0f;
    const float campo_y = campo_area.y + campo_area.height / 2.0f;

    // Césped y borde
    DrawRectangleRec(campo_area, DARKGREEN);
    DrawRectangleLinesEx(campo_area, 3, RAYWHITE);

    // Línea central y círculo central
    DrawLineEx({campo_x, campo_area.y}, {campo_x, campo_area.y + campo_area.height}, 3, RAYWHITE);
    DrawCircleLinesV({campo_x, campo_y}, 60, RAYWHITE);

    // Porterías (izquierda y derecha)
    const float py = campo_y - campo.porteria_ancho / 2.0f;
    DrawRectangleLinesEx({campo_area.x - campo.porteria_fondo, py, campo.porteria_fondo, campo.porteria_ancho}, 3, RAYWHITE);
    DrawRectangleLinesEx({campo_area.x + campo_area.width, py, campo.porteria_fondo, campo.porteria_ancho}, 3, RAYWHITE);
}

void DibujarEntidad(const Entidad& ent) {
    DrawCircleV(ent.Pos(), ent.Radio(), ent.ColorBase());
    DrawCircleLinesV(ent.Pos(), ent.Radio(), RAYWHITE);
}

void DibujarPunteria(const Apuntar& punteria, const Entidad &ent) {
    if (!punteria.Activo()) return;

    const float p = punteria.Potencia();
    const Color color = {static_cast<unsigned char>(255 * p),
                         static_cast<unsigned char>(255 * (1.0f - p)), 0, 255};

    // La flecha se dibuja al doble de la dirección para que se vea bien
    const Vector2 fin = Vector2Add(ent.Pos(), Vector2Scale(punteria.Direccion(), 2.0f));
    DrawLineEx(ent.Pos(), fin, 4, color);
    DrawCircleV(fin, 6, color);
}
} 