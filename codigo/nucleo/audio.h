#ifndef AUDIO_H
#define AUDIO_H

#include <string>
#include <vector>
#include "raylib.h"

// Musica y efectos de sonido (RAII: abre el audio en el constructor y lo cierra en el destructor).
// Archivos en assets/audio/ (sirven .ogg, .mp3 o .wav):
//   musica_menu            -> se repite en todas las pantallas de menu
//   partido/ (carpeta)     -> todas las canciones de esta carpeta suenan en el partido,
//                             una tras otra y en orden aleatorio
//   golpe, rebote, lanzar, gol, click -> efectos
// Si falta un archivo, ese sonido no suena y el juego sigue normal.
class Audio {
public:
    enum class Efecto { Golpe, Rebote, Lanzar, Gol, Click, Cantidad };

    Audio();
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    void Actualizar();   // Cada frame: mantiene la musica sonando y pasa a la siguiente cancion
    void Reproducir(Efecto efecto, float intensidad = 1.0f);   // intensidad de 0 a 1

    // Si ya esta sonando esa musica no se reinicia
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
