#ifndef TETROMINO_H
#define TETROMINO_H
#include <stdint.h>



#define TAM 4

typedef struct {
    int forma[TAM][TAM];
    int x;
    int y;
    uint8_t color;
} Tetromino;

Tetromino crearTetrominoAleatorio();
void dibujarTetromino(int** tablero, Tetromino t, int filas, int columnas);

int esMovimientoValido(int** tablero, Tetromino t, int nuevaX, int nuevaY, int filas, int columnas);
void fijarTetromino(int** tablero, Tetromino t);
void rotarDerecha(Tetromino* t);


//void copiarForma(int destino[TAM][TAM], int origen[TAM][TAM]);

#endif // TETROMINO_H_INCLUDED
