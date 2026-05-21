#ifndef SAVE_H_INCLUDED
#define SAVE_H_INCLUDED

#include "tetromino.h"

typedef struct {

    int score;
    int nivel;

    Tetromino actual;
    Tetromino siguiente;

} EstadoPartida;

void guardarPartida(int** tablero, EstadoPartida estado);

int cargarPartida(int** tablero, EstadoPartida* estado);

#endif // SAVE_H_INCLUDED
