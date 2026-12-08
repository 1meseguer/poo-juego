#ifndef JUEGO_H
#define JUEGO_H

#include <memory>
#include <string>
#include <utility>
#include "raylib.h"
#include "nucleo/estado.h"
#include "nucleo/audio.h"

class Juego {
public:
    explicit Juego(const char* titulo);   // abre ventana y carga todo lo global
    ~Juego();   // aqui se cierra todo al reves de como se abrio
    Juego(const Juego&) = delete;   // sin copias, si no se cerraria la ventana dos veces
    Juego& operator=(const Juego&) = delete;

    void Ejecutar();
    void Salir() { ejecutandose = false; }

    // no cambia en seco, lo deja pendiente para el siguiente frame y asi no se borra la pantalla que esta corriendo
    template <typename TipoDeEstado, typename... Argumentos>
    void CambiarEstado(Argumentos&&... argumentos) {
        estado_siguiente = std::make_unique<TipoDeEstado>(*this, std::forward<Argumentos>(argumentos)...);
    }

    Audio& GetAudio() { return *audio; }

    bool PantallaCompleta() const { return IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE); }
    void AlternarPantallaCompleta();

private:
    Rectangle AreaEnLaVentana() const;
    void MostrarAviso(const char* texto);
    void DibujarAviso(Rectangle area) const;

    // puntero a la base, puede ser cualquier pantalla
    std::unique_ptr<Estado> estado_actual;
    std::unique_ptr<Estado> estado_siguiente;
    std::unique_ptr<Audio> audio;
    bool ejecutandose = true;

    RenderTexture2D lienzo{};   // todo se dibuja aqui en 1080p y luego se escala a la ventana
    std::string texto_aviso;
    float tiempo_aviso = 0.0f;
};

#endif
