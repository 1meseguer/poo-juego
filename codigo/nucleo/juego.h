#ifndef JUEGO_H
#define JUEGO_H

#include <memory>
#include <string>
#include <utility>
#include "raylib.h"
#include "nucleo/estado.h"
#include "nucleo/audio.h"

// Abre la ventana, guarda la pantalla actual (Estado) y corre el ciclo principal.
// Tambien maneja lo que es de todo el juego: audio, pantalla completa y pixelado.
class Juego {
public:
    explicit Juego(const char* titulo);
    ~Juego();
    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

    void Ejecutar();
    void Salir() { ejecutandose = false; }

    // Cambia de pantalla al empezar el siguiente frame. Los argumentos extra van al
    // constructor de la pantalla, por ejemplo CambiarEstado<EstadoJuego>("ROJOS", "AZULES")
    template <typename TipoDeEstado, typename... Argumentos>
    void CambiarEstado(Argumentos&&... argumentos) {
        estado_siguiente = std::make_unique<TipoDeEstado>(*this, std::forward<Argumentos>(argumentos)...);
    }

    Audio& GetAudio() { return *audio; }

    bool PantallaCompleta() const { return IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE); }
    void AlternarPantallaCompleta();            // Tambien con F11

    int NivelPixelado() const;
    void CambiarPixelado(int direccion = 1);    // 1 = siguiente nivel, -1 = anterior. Tambien con F2

private:
    Rectangle AreaEnLaVentana() const;   // Donde cabe la imagen 16:9 dentro de la ventana
    void MostrarAviso(const char* texto);
    void DibujarAviso(Rectangle area) const;

    std::unique_ptr<Estado> estado_actual;
    std::unique_ptr<Estado> estado_siguiente;
    std::unique_ptr<Audio> audio;
    bool ejecutandose = true;

    RenderTexture2D lienzo{};   // Todo se dibuja aqui, a 1920x1080
    std::string texto_aviso;    // Copia propia: TextFormat reutiliza su memoria cada frame
    float tiempo_aviso = 0.0f;
};

#endif
