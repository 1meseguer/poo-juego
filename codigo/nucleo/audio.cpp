#include "nucleo/audio.h"
#include "nucleo/rutas.h"
#include "raymath.h"
#include <algorithm>

namespace {
std::string BuscarAudio(const std::string& nombre) {
    return BuscarAsset("audio/" + nombre, {".ogg", ".mp3", ".wav"});
}

std::vector<std::string> CancionesDeCarpeta(const std::string& carpeta) {
    std::vector<std::string> canciones;
    const std::string ruta = BuscarAsset(carpeta);
    if (ruta.empty() || !DirectoryExists(ruta.c_str())) return canciones;
    FilePathList archivos = LoadDirectoryFiles(ruta.c_str());
    for (unsigned int indice = 0; indice < archivos.count; ++indice)
        if (IsFileExtension(archivos.paths[indice], ".ogg;.mp3;.wav;.OGG;.MP3;.WAV"))
            canciones.emplace_back(archivos.paths[indice]);
    UnloadDirectoryFiles(archivos);
    std::sort(canciones.begin(), canciones.end());
    return canciones;
}
}

Audio::Audio() {
    InitAudioDevice();

    cancion_de_menu = BuscarAudio("musica_menu");
    canciones_de_partido = CancionesDeCarpeta("audio/partido");
    if (canciones_de_partido.empty() && !cancion_de_menu.empty()) canciones_de_partido.push_back(cancion_de_menu);   // si la carpeta esta vacia usa la del menu y ya
    TraceLog(LOG_INFO, "TOTOPO: musica de menu: %s | canciones de partido: %d",
             cancion_de_menu.empty() ? "(no hay)" : cancion_de_menu.c_str(), static_cast<int>(canciones_de_partido.size()));

    const char* nombres[cantidad_efectos] = {"golpe", "rebote", "lanzar", "gol", "click"};
    for (int indice = 0; indice < cantidad_efectos; ++indice) {
        const std::string ruta = BuscarAudio(nombres[indice]);
        if (ruta.empty()) continue;
        efectos[indice] = LoadSound(ruta.c_str());
        hay_efecto[indice] = efectos[indice].frameCount > 0;   // si sale false revisar que el archivo no este corrupto
        if (!hay_efecto[indice]) TraceLog(LOG_WARNING, "TOTOPO: no se pudo cargar el sonido %s", ruta.c_str());
    }
}

Audio::~Audio() {
    if (hay_musica) UnloadMusicStream(musica);
    for (int indice = 0; indice < cantidad_efectos; ++indice)
        if (hay_efecto[indice]) UnloadSound(efectos[indice]);
    CloseAudioDevice();
}

void Audio::TocarCancion(const std::string& ruta, bool repetir) {
    if (hay_musica) UnloadMusicStream(musica);
    hay_musica = false;
    if (ruta.empty()) return;

    musica = LoadMusicStream(ruta.c_str());
    hay_musica = musica.frameCount > 0;
    if (!hay_musica) {   // ojo con mp3 raros o webm renombrados, aqui truenan
        TraceLog(LOG_WARNING, "TOTOPO: NO se pudo cargar la cancion (formato no soportado): %s", ruta.c_str());
        return;
    }
    musica.looping = repetir;
    SetMusicVolume(musica, volumen_musica);
    PlayMusicStream(musica);
}

void Audio::TocarMusicaDeMenu() {
    if (lista_actual == Lista::Menu) return;
    lista_actual = Lista::Menu;
    TocarCancion(cancion_de_menu, true);
}

void Audio::TocarMusicaDePartido() {
    if (lista_actual == Lista::Partido) return;
    lista_actual = Lista::Partido;
    SiguienteCancionDePartido();
}

void Audio::SiguienteCancionDePartido() {
    const int cantidad = static_cast<int>(canciones_de_partido.size());
    if (cantidad == 0) { TocarCancion("", false); return; }

    int siguiente = GetRandomValue(0, cantidad - 1);
    if (cantidad > 1 && siguiente == ultima_cancion_de_partido) siguiente = (siguiente + 1) % cantidad;   // se brinca a la de al lado si salio repetida
    ultima_cancion_de_partido = siguiente;
    TocarCancion(canciones_de_partido[siguiente], cantidad == 1);
}

void Audio::Actualizar() {
    if (!hay_musica) return;
    UpdateMusicStream(musica);
    if (lista_actual == Lista::Partido && !IsMusicStreamPlaying(musica)) SiguienteCancionDePartido();   // en partido cuando acaba una pone otra al azar
}

void Audio::Reproducir(Efecto efecto, float intensidad) {
    const int indice = static_cast<int>(efecto);
    if (!hay_efecto[indice] || volumen_efectos <= 0.0f) return;
    SetSoundVolume(efectos[indice], volumen_efectos * intensidad);
    PlaySound(efectos[indice]);
}

void Audio::CambiarVolumenMusica(float cambio) {
    volumen_musica = Clamp(volumen_musica + cambio, 0.0f, 1.0f);
    if (hay_musica) SetMusicVolume(musica, volumen_musica);
}

void Audio::CambiarVolumenEfectos(float cambio) {
    volumen_efectos = Clamp(volumen_efectos + cambio, 0.0f, 1.0f);
    Reproducir(Efecto::Click);   // suena para escuchar como quedo el volumen
}
