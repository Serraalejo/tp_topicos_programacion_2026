#include <stdlib.h>
#include "tetromino.h"

int formas[7][TAM][TAM] = {
    {{0,0,0,0},
     {1,1,1,1},
     {0,0,0,0},
     {0,0,0,0}}, // I

    {{1,0,0,0},
     {1,1,1,0},
     {0,0,0,0},
     {0,0,0,0}}, // J

    {{0,0,1,0},
     {1,1,1,0},
     {0,0,0,0},
     {0,0,0,0}}, // L

    {{1,1,0,0},
     {1,1,0,0},
     {0,0,0,0},
     {0,0,0,0}}, // O

    {{0,1,1,0},
     {1,1,0,0},
     {0,0,0,0},
     {0,0,0,0}}, // S

    {{0,1,0,0},
     {1,1,1,0},
     {0,0,0,0},
     {0,0,0,0}},// T

    {{1,1,0,0},
     {0,1,1,0},
     {0,0,0,0},
     {0,0,0,0}}  // Z

};

void copiarForma(int dest[TAM][TAM], int src[TAM][TAM]) {
    for (int i = 0; i < TAM; i++)
        for (int j = 0; j < TAM; j++)
            dest[i][j] = src[i][j];
}

Tetromino crearTetrominoAleatorio() {

    Tetromino t;

    int tipo = rand() % 7;

    copiarForma(t.forma, formas[tipo]);

    switch(tipo) {

        case 0:
            t.color = 11; // cyan
            break;

        case 1:
            t.color = 1; // azul
            break;

        case 2:
            t.color = 6; // naranja
            break;

        case 3:
            t.color = 14; // amarillo
            break;

        case 4:
            t.color = 10; // verde
            break;

        case 5:
            t.color = 13; // violeta
            break;

        case 6:
            t.color = 12; // rojo
            break;
    }

    t.x = 0;
    t.y = 3;

    return t;
}

void dibujarTetromino(int** tablero, Tetromino t, int filas, int columnas)
{
    // ESTA FUNCIÓN YA NO SE USA
}


int esMovimientoValido(int** tablero, Tetromino t, int nuevaX, int nuevaY, int filas, int columnas)
{

    for (int i = 0; i < TAM; i++)
    {
        for (int j = 0; j < TAM; j++)
        {

            if (t.forma[i][j] == 1)
            {

                int x = nuevaX + i;
                int y = nuevaY + j;

                // fuera del tablero
                if (x < 0 || x >= filas || y < 0 || y >= columnas)
                {
                    return 0;
                }

                // colisión con otra pieza
                if (tablero[x][y] != 0)
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}

void fijarTetromino(int** tablero, Tetromino t)
{
    for (int i = 0; i < TAM; i++)
    {
        for (int j = 0; j < TAM; j++)
        {
            if (t.forma[i][j] == 1)
            {
                tablero[t.x + i][t.y + j] = t.color;
            }
        }
    }
}

void rotarDerecha(Tetromino* t) {

    int temp[TAM][TAM];

    // rotación 90° clockwise
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            temp[j][TAM - 1 - i] = t->forma[i][j];
        }
    }

    // copiar resultado
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            t->forma[i][j] = temp[i][j];
        }
    }
}
