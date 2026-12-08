#ifndef ENTIDAD_H
#define ENTIDAD_H

#include "raylib.h"

// base de todo lo que rueda o choca, ficha balon y rebotador heredan de aqui para no repetir posicion velocidad y masa
class Entidad {
public:
    Entidad(Vector2 posicion, float radio, float masa, float friccion);   // las hijas mandan sus numeros por aqui y ya quedan listas
    virtual ~Entidad() = default;   // virtual por si alguna vez se borra una hija desde un puntero a entidad

    virtual void Actualizar(float delta_tiempo) { Mover(delta_tiempo); }   // por default solo se mueve, balon y rebotador lo cambian

    void Mover(float delta_tiempo);
    void Impulso(Vector2 impulso);
    void Colocar(Vector2 nueva_posicion);
    void Empujar(Vector2 desplazamiento);
    float Rebotar(Vector2 normal, float restitucion);
    void Detener() { velocidad = {0.0f, 0.0f}; }

    // puras virtuales, cada hija dice su color y su sprite y la vista dibuja sin saber cual es
    virtual Color ColorBase() const = 0;
    virtual const char* NombreSprite() const = 0;
    virtual float EscalaDeDibujo() const { return 1.0f; }   // solo el rebotador la cambia para inflarse

    Vector2 Posicion() const { return posicion; }
    Vector2 Velocidad() const { return velocidad; }
    float Radio() const { return radio; }
    float Masa() const { return masa; }
    float Angulo() const { return angulo; }
    bool Quieto() const { return velocidad.x == 0.0f && velocidad.y == 0.0f; }   // mover la deja en cero exacto cuando va lento, por eso se compara con 0

protected:
    Vector2 posicion;
    Vector2 velocidad{0.0f, 0.0f};
    float radio;
    float masa;
    float friccion;
    float angulo = 0.0f;
    float giro = 1.0f;   // que tanto rueda la imagen, no afecta la fisica
};

#endif
