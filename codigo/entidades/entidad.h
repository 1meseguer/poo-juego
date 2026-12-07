#ifndef ENTIDAD_H
#define ENTIDAD_H

#include "raylib.h"

// Clase base abstracta de todo objeto fisico de la cancha (fichas, balon y rebotadores).
// Los atributos son protected: solo cambian con metodos que tienen sentido
// en el juego (Mover, Impulso, Colocar, Empujar, Rebotar).
class Entidad {
public:
    Entidad(Vector2 posicion, float radio, float masa, float friccion);
    virtual ~Entidad() = default;

    // Un paso de fisica. Es virtual para que cada tipo agregue lo suyo (el balon deja estela).
    virtual void Actualizar(float delta_tiempo) { Mover(delta_tiempo); }

    void Mover(float delta_tiempo);
    void Impulso(Vector2 impulso);                       // velocidad += impulso / masa
    void Colocar(Vector2 nueva_posicion);                // Teletransporta y detiene
    void Empujar(Vector2 desplazamiento);                // Separa cuerpos encimados
    float Rebotar(Vector2 normal, float restitucion);    // Devuelve la rapidez del impacto
    void Detener() { velocidad = {0.0f, 0.0f}; }

    virtual Color ColorBase() const = 0;           // Color de respaldo si falta la imagen
    virtual const char* NombreSprite() const = 0;  // Nombre de la imagen en assets/
    virtual float EscalaDeDibujo() const { return 1.0f; }   // Para animaciones (el rebotador se infla)

    Vector2 Posicion() const { return posicion; }
    Vector2 Velocidad() const { return velocidad; }
    float Radio() const { return radio; }
    float Masa() const { return masa; }
    float Friccion() const { return friccion; }
    float Angulo() const { return angulo; }        // Grados, para girar la imagen
    bool Quieto() const { return velocidad.x == 0.0f && velocidad.y == 0.0f; }

protected:
    Vector2 posicion;
    Vector2 velocidad{0.0f, 0.0f};
    float radio;
    float masa;
    float friccion;
    float angulo = 0.0f;
    float giro = 1.0f;   // Que tanto gira la imagen al deslizarse
};

#endif
