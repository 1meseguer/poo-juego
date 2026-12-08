#include "nucleo/juego.h"
#include "nucleo/pantalla.h"
#include "vista/fondo_juego.h"
#include "vista/fuentes.h"
#include "vista/texto.h"
#include <algorithm>

Juego::Juego(const char* titulo) {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(pantalla::ancho, pantalla::alto, titulo);
    SetExitKey(KEY_NULL);   // esc ya no cierra, lo usa la pausa
    SetTargetFPS(60);
    SetWindowMinSize(640, 360);

    // la ventana arranca al tamaño que quepa en el monitor sin pasarse de 1080p
    const int monitor = GetCurrentMonitor();
    const float escala = std::min({1.0f, GetMonitorWidth(monitor) * 0.9f / pantalla::ancho_interno,
                                   GetMonitorHeight(monitor) * 0.85f / pantalla::alto_interno});
    const int ancho_ventana = static_cast<int>(pantalla::ancho_interno * escala);
    const int alto_ventana = static_cast<int>(pantalla::alto_interno * escala);
    SetWindowSize(ancho_ventana, alto_ventana);
    SetWindowPosition((GetMonitorWidth(monitor) - ancho_ventana) / 2, (GetMonitorHeight(monitor) - alto_ventana) / 2);

    Fuentes::Cargar();
    FondoJuego::Cargar();
    audio = std::make_unique<Audio>();   // despues de initwindow o no jala
    lienzo = LoadRenderTexture(pantalla::ancho_interno, pantalla::alto_interno);
    SetTextureFilter(lienzo.texture, TEXTURE_FILTER_BILINEAR);
}

Juego::~Juego() {
    estado_actual.reset();   // primero las pantallas porque todavia usan audio y texturas
    estado_siguiente.reset();
    audio.reset();
    UnloadRenderTexture(lienzo);
    FondoJuego::Descargar();
    Fuentes::Descargar();
    CloseWindow();   // siempre al final
}

void Juego::AlternarPantallaCompleta() {
    ToggleBorderlessWindowed();
    MostrarAviso(PantallaCompleta() ? "PANTALLA COMPLETA" : "VENTANA");
}

void Juego::MostrarAviso(const char* texto) {
    texto_aviso = texto;
    tiempo_aviso = 1.5f;
}

Rectangle Juego::AreaEnLaVentana() const {
    const float ancho_ventana = static_cast<float>(GetScreenWidth());
    const float alto_ventana = static_cast<float>(GetScreenHeight());
    // escala parejo y centra, lo que sobra queda en negro
    const float escala = std::min(ancho_ventana / pantalla::ancho, alto_ventana / pantalla::alto);
    const float ancho = pantalla::ancho * escala, alto = pantalla::alto * escala;
    return {(ancho_ventana - ancho) / 2.0f, (alto_ventana - alto) / 2.0f, ancho, alto};
}

void Juego::DibujarAviso(Rectangle area) const {
    if (tiempo_aviso <= 0.0f) return;
    Camera2D camara{};
    camara.offset = {area.x, area.y};
    camara.zoom = area.width / pantalla::ancho;
    BeginMode2D(camara);
    const float opacidad = std::min(1.0f, tiempo_aviso / 0.3f);
    DrawRectangleRounded({pantalla::ancho / 2.0f - 300, pantalla::alto - 84.0f, 600, 40}, 0.5f, 8, Fade(BLACK, 0.7f * opacidad));
    vista::TextoCentrado(texto_aviso.c_str(), pantalla::ancho / 2.0f, pantalla::alto - 74.0f, 20, Fade(RAYWHITE, opacidad));
    EndMode2D();
}

void Juego::Ejecutar() {
    while (ejecutandose && !WindowShouldClose()) {
        if (estado_siguiente) estado_actual = std::move(estado_siguiente);   // aqui si se cambia de pantalla, al inicio del frame
        if (!estado_actual) break;

        if (IsKeyPressed(KEY_F11)) AlternarPantallaCompleta();

        const Rectangle area = AreaEnLaVentana();
        // el mouse se traduce a coords de 1280x720, si el click sale chueco revisar esto
        SetMouseOffset(static_cast<int>(-area.x), static_cast<int>(-area.y));
        SetMouseScale(pantalla::ancho / area.width, pantalla::alto / area.height);

        const float delta_tiempo = GetFrameTime();
        audio->Actualizar();
        estado_actual->Actualizar(delta_tiempo);   // polimorfismo, no sabe que pantalla es y no le importa
        tiempo_aviso -= delta_tiempo;

        Camera2D camara_1080p{};
        camara_1080p.zoom = static_cast<float>(pantalla::ancho_interno) / pantalla::ancho;
        BeginTextureMode(lienzo);
        ClearBackground(BLACK);
        BeginMode2D(camara_1080p);
        estado_actual->Dibujar();
        EndMode2D();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        const Rectangle todo_el_lienzo = {0, 0, static_cast<float>(pantalla::ancho_interno), -static_cast<float>(pantalla::alto_interno)};   // alto negativo porque el render texture sale de cabeza
        DrawTexturePro(lienzo.texture, todo_el_lienzo, area, {0, 0}, 0.0f, WHITE);
        DibujarAviso(area);
        EndDrawing();
    }
}
