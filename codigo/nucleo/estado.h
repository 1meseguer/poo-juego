#ifndef ESTADO_H
#define ESTADO_H

class Juego;

// base abstracta de todas las pantallas
class Estado {
public:
    explicit Estado(Juego& juego) : juego(juego) {}   // el constructor deja guardada la referencia al juego para que cada pantalla pueda cambiar de estado
    virtual ~Estado() = default;   // virtual para que al borrar por el puntero base se limpie tambien la pantalla hija

    virtual void Actualizar(float delta_tiempo) = 0;   // puro virtual, polimorfismo, juego llama esto y cada pantalla hace lo suyo
    virtual void Dibujar() = 0;

protected:
    Juego& juego;
};

#endif
