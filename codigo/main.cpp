#include "nucleo/juego.h"
#include "estados/e_menu.h"

int main() {
    Juego juego(1280, 720, "Juego");
    juego.CambiarEstado<EstadoMenu>();
    juego.Ejecucion();
    return 0;
}