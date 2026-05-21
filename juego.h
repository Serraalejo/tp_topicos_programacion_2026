#ifndef JUEGO_H_INCLUDED
#define JUEGO_H_INCLUDED

#include "tetromino.h"

void reiniciarJuego(
    int** tablero,
    Tetromino* actual,
    Tetromino* siguiente,
    int* score,
    int* nivel
);


#endif // JUEGO_H_INCLUDED
