#ifndef ESTADO_H
#define ESTADO_H

class Juego;

// base abstracta de todas las pantallas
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
