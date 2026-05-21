#include "juego.h"
#include "tablero.h"

void reiniciarJuego(
    int** tablero,
    Tetromino* actual,
    Tetromino* siguiente,
    int* score,
    int* nivel)
{
    inicializarTablero(
        tablero,
        FILAS,
        COLUMNAS
    );

    *actual = crearTetrominoAleatorio();

    *siguiente = crearTetrominoAleatorio();

    *score = 0;

    *nivel = 1;
}
