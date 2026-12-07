#ifndef ESTADO_H
#define ESTADO_H

class Juego;

// Clase base abstracta de cada pantalla (menu, partido, configuracion...).
// Juego guarda la pantalla actual y llama a Actualizar y Dibujar cada frame.
class Estado {
public:
    explicit Estado(Juego& juego) : juego(juego) {}
    virtual ~Estado() = default;

    virtual void Actualizar(float delta_tiempo) = 0;
    virtual void Dibujar() = 0;

protected:
    Juego& juego;
};

#endif
