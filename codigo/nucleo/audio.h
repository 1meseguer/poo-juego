#ifndef AUDIO_H
#define AUDIO_H

#include <string>
#include <vector>
#include "raylib.h"

class Audio {
public:
    enum class Efecto { Golpe, Rebote, Lanzar, Gol, Click, Cantidad };

    Audio();
    ~Audio();
    Audio(const Audio&) = delete;   
    Audio& operator=(const Audio&) = delete;

    void Actualizar();  
    void Reproducir(Efecto efecto, float intensidad = 1.0f);

    void TocarMusicaDeMenu();
    void TocarMusicaDePartido();

    void CambiarVolumenMusica(float cambio);
    void CambiarVolumenEfectos(float cambio);
    float VolumenMusica() const { return volumen_musica; }
    float VolumenEfectos() const { return volumen_efectos; }

private:
    enum class Lista { Ninguna, Menu, Partido };
    static constexpr int cantidad_efectos = static_cast<int>(Efecto::Cantidad);

    void TocarCancion(const std::string& ruta, bool repetir);
    void SiguienteCancionDePartido();

    Music musica{};
    bool hay_musica = false;
    Lista lista_actual = Lista::Ninguna;
    std::string cancion_de_menu;
    std::vector<std::string> canciones_de_partido;
    int ultima_cancion_de_partido = -1;   

    Sound efectos[cantidad_efectos]{};
    bool hay_efecto[cantidad_efectos]{};
    float volumen_musica = 0.5f;
    float volumen_efectos = 0.7f;
};

#endif
