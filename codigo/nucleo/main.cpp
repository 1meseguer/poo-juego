#include "nucleo/juego.h"
#include "estados/e_menu.h"

int main() {
    Juego juego("TOTOPO STRIKE!");
    juego.CambiarEstado<EstadoMenu>();   
    juego.Ejecutar();
    return 0;
}