#include "nucleo/audio.h"
#include "nucleo/rutas.h"
#include "raymath.h"
#include <algorithm>

namespace {
std::string BuscarAudio(const std::string& nombre) {
    return BuscarAsset("audio/" + nombre, {".ogg", ".mp3", ".wav"});
}

// Todas las canciones de una carpeta, en orden alfabetico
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

    // Musica
    cancion_de_menu = BuscarAudio("musica_menu");
    if (cancion_de_menu.empty()) cancion_de_menu = BuscarAudio("musica");   // Nombre de versiones anteriores
    canciones_de_partido = CancionesDeCarpeta("audio/partido");
    if (canciones_de_partido.empty() && !cancion_de_menu.empty()) canciones_de_partido.push_back(cancion_de_menu);
    TraceLog(LOG_INFO, "TOTOPO: musica de menu: %s | canciones de partido: %d",
             cancion_de_menu.empty() ? "(no hay)" : cancion_de_menu.c_str(), static_cast<int>(canciones_de_partido.size()));

    // Efectos
    const char* nombres[cantidad_efectos] = {"golpe", "rebote", "lanzar", "gol", "click"};
    for (int indice = 0; indice < cantidad_efectos; ++indice) {
        const std::string ruta = BuscarAudio(nombres[indice]);
        if (ruta.empty()) continue;
        efectos[indice] = LoadSound(ruta.c_str());
        hay_efecto[indice] = efectos[indice].frameCount > 0;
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
    if (!hay_musica) {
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

    // Al azar, pero sin repetir la que acaba de sonar
    int siguiente = GetRandomValue(0, cantidad - 1);
    if (cantidad > 1 && siguiente == ultima_cancion_de_partido) siguiente = (siguiente + 1) % cantidad;
    ultima_cancion_de_partido = siguiente;
    TocarCancion(canciones_de_partido[siguiente], cantidad == 1);   // Si solo hay una, se repite
}

void Audio::Actualizar() {
    if (!hay_musica) return;
    UpdateMusicStream(musica);
    // En el partido, cuando termina una cancion empieza otra
    if (lista_actual == Lista::Partido && !IsMusicStreamPlaying(musica)) SiguienteCancionDePartido();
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
    Reproducir(Efecto::Click);   // Para escuchar como queda
}
