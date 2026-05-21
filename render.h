#ifndef RENDER_H_INCLUDED
#define RENDER_H_INCLUDED

#include "tablero.h"
#include "tetromino.h"
#include <string.h>
#include <stdint.h>  //----

void dibujarTablero(int** tablero, Tetromino actual, Tetromino siguiente, int pausa, int score, int nivel);
void dibujarTexto(int x, int y, char texto[], uint8_t color);
void dibujarLetra(int x, int y, char letra, uint8_t color);


#endif // RENDER_H_INCLUDED
