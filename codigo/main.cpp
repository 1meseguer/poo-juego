#include "nucleo/juego.h"
#include "estados/e_menu.h"

int main() {
    Juego juego("TOTOPO STRIKE!");
    juego.CambiarEstado<EstadoMenu>();   // arranca en el menu, de ahi cada pantalla pide la siguiente
    juego.Ejecutar();
    return 0;
}