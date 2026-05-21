#include "render.h"
#include "GBT/gbt.h"
#include <stdio.h>

#define TAM_BLOQUE 20

// colores
#define NEGRO 0
#define COLOR_FANTASMA 8

// dibuja un bloque
void dibujarBloque(int x, int y, uint8_t color)
{
    // relleno
    for (int i = 1; i < TAM_BLOQUE - 1; i++) {

        for (int j = 1; j < TAM_BLOQUE - 1; j++) {

            gbt_dibujar_pixel(
                x + j,
                y + i,
                color
            );
        }
    }

    // borde claro
    for (int i = 0; i < TAM_BLOQUE; i++) {

        gbt_dibujar_pixel(x + i, y, 15);

        gbt_dibujar_pixel(x, y + i, 15);
    }

    // borde oscuro
    for (int i = 0; i < TAM_BLOQUE; i++) {

        gbt_dibujar_pixel(
            x + i,
            y + TAM_BLOQUE - 1,
            8
        );

        gbt_dibujar_pixel(
            x + TAM_BLOQUE - 1,
            y + i,
            8
        );
    }
}

void dibujarRectangulo(int x, int y, int ancho, int alto, uint8_t color)
{

    // horizontal arriba
    for (int i = 0; i < ancho; i++) {

        gbt_dibujar_pixel(x + i, y, color);

        gbt_dibujar_pixel(
            x + i,
            y + alto,
            color
        );
    }

    // verticales
    for (int i = 0; i < alto; i++) {

        gbt_dibujar_pixel(x, y + i, color);

        gbt_dibujar_pixel(
            x + ancho,
            y + i,
            color
        );
    }
}


void dibujarGrid()
{
    uint8_t color = 8; // gris

    // líneas verticales
    for (int x = 0;
         x <= COLUMNAS * TAM_BLOQUE;
         x += TAM_BLOQUE)
    {
        for (int y = 0;
             y <= FILAS * TAM_BLOQUE;
             y++)
        {
            gbt_dibujar_pixel(x, y, color);
        }
    }

    // líneas horizontales
    for (int y = 0;
         y <= FILAS * TAM_BLOQUE;
         y += TAM_BLOQUE)
    {
        for (int x = 0;
             x <= COLUMNAS * TAM_BLOQUE;
             x++)
        {
            gbt_dibujar_pixel(x, y, color);
        }
    }
}


// dibujar todo
void dibujarTablero(int** tablero, Tetromino actual, Tetromino siguiente, int pausa, int score, int nivel)
{
    // limpiar pantalla
    gbt_borrar_backbuffer(NEGRO);

    char texto[50];

    sprintf(texto, "SCORE");
    dibujarTexto(260, 10, texto, 15);

    sprintf(texto, "%d", score);
    dibujarTexto(280, 35, texto, 14);

    sprintf(texto, "LEVEL");
    dibujarTexto(260, 80, texto, 15);

    sprintf(texto, "%d", nivel);
    dibujarTexto(280, 105, texto, 11);


    if (pausa)
    {
    dibujarRectangulo(  //hay que hacer con gbt
        40,
        150,
        120,
        40,
        15
        );
    }

    // =========================
    // BORDE TABLERO
    // =========================

dibujarRectangulo(
    0,
    0,
    COLUMNAS * TAM_BLOQUE,
    FILAS * TAM_BLOQUE,
    15
);

    dibujarGrid();

    // =========================
    // TABLERO FIJO
    // =========================

    for (int i = 0; i < FILAS; i++) {

        for (int j = 0; j < COLUMNAS; j++) {

            // cualquier valor != 0 es bloque
            if (tablero[i][j] != 0) {

                dibujarBloque(
                    j * TAM_BLOQUE,
                    i * TAM_BLOQUE,
                    tablero[i][j]
                );
            }
        }
    }

    // =========================
    // GHOST PIECE
    // =========================

    Tetromino ghost = actual;


    // bajar hasta colisionar
    while (esMovimientoValido(
            tablero,
            ghost,
            ghost.x + 1,
            ghost.y,
            FILAS,
            COLUMNAS))
    {
        ghost.x++;
    }


    // dibujar ghost
    for (int i = 0; i < TAM; i++) {

        for (int j = 0; j < TAM; j++) {

            if (ghost.forma[i][j] == 1) {

                int x = (ghost.y + j) * TAM_BLOQUE;
                int y = (ghost.x + i) * TAM_BLOQUE;

                dibujarBloque(
                    x,
                    y,
                    COLOR_FANTASMA
                );
            }
        }
    }

    // =========================
    // PIEZA ACTUAL
    // =========================

    for (int i = 0; i < TAM; i++) {

        for (int j = 0; j < TAM; j++) {

            if (actual.forma[i][j] == 1) {

                int x = (actual.y + j) * TAM_BLOQUE;
                int y = (actual.x + i) * TAM_BLOQUE;

                dibujarBloque(
                    x,
                    y,
                    actual.color
                );
            }
        }
    }

    // =========================
    // NEXT PIECE
    // =========================

    dibujarTexto(260, 140, "NEXT", 15);
    int offsetX = 280;
    int offsetY = 170;

    for (int i = 0; i < TAM; i++) {

        for (int j = 0; j < TAM; j++) {

            if (siguiente.forma[i][j] == 1) {

                dibujarBloque(
                offsetX + (j * TAM_BLOQUE),
                offsetY + (i * TAM_BLOQUE),
                siguiente.color
                );
            }
        }
    }


    if (pausa)
{
    dibujarTexto(70, 180, "PAUSA", 15);
}

    // mostrar pantalla
    gbt_volcar_backbuffer();

}


void dibujarLetra(
    int x,
    int y,
    char letra,
    uint8_t color)
{
    switch(letra)
    {
        case 'P':

            for(int i=0;i<20;i++)
            {
                gbt_dibujar_pixel(x, y+i, color);
            }

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+i, y, color);
                gbt_dibujar_pixel(x+i, y+10, color);
            }

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+10, y+i, color);
            }

        break;

        case 'L':

            for(int i=0;i<20;i++)
            {
                gbt_dibujar_pixel(x, y+i, color);
            }

            for(int i=0;i<12;i++)
            {
                gbt_dibujar_pixel(x+i, y+20, color);
            }

        break;

        case 'A':

            for(int i=0;i<20;i++)
            {
                gbt_dibujar_pixel(x, y+i, color);
                gbt_dibujar_pixel(x+10, y+i, color);
            }

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+i, y, color);
                gbt_dibujar_pixel(x+i, y+10, color);
            }

        break;

        case 'Y':

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+i, y+i, color);
                gbt_dibujar_pixel(x+20-i, y+i, color);
            }

            for(int i=10;i<20;i++)
            {
                gbt_dibujar_pixel(x+10, y+i, color);
            }

        break;

        case 'O':

            for(int i=0;i<20;i++)
            {
                gbt_dibujar_pixel(x, y+i, color);
                gbt_dibujar_pixel(x+10, y+i, color);
            }

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+i, y, color);
                gbt_dibujar_pixel(x+i, y+20, color);
            }

        break;

        case 'D':

            for(int i=0;i<20;i++)
            {
                gbt_dibujar_pixel(x, y+i, color);
                gbt_dibujar_pixel(x+10, y+i, color);
            }

            for(int i=0;i<10;i++)
            {
                gbt_dibujar_pixel(x+i, y, color);
                gbt_dibujar_pixel(x+i, y+20, color);
            }

        break;

        case 'E':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

break;

case 'M':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
        gbt_dibujar_pixel(x+14, y+i, color);
    }

    for(int i=0;i<8;i++)
    {
        gbt_dibujar_pixel(x+i, y+i, color);
        gbt_dibujar_pixel(x+14-i, y+i, color);
    }

break;

    case 'N':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
        gbt_dibujar_pixel(x+12, y+i, color);
    }

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(
            x + (i/2),
            y + i,
            color
        );
    }

break;

case 'R':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y+10+i, color);
    }

break;

    case 'T':

    for(int i=0;i<12;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
    }

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+6, y+i, color);
    }

break;

case 'C':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

break;

case 'G':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=5;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y+10, color);
    }

    for(int i=10;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

break;

    case 'X':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x + (i/2), y+i, color);
        gbt_dibujar_pixel(x + 10 - (i/2), y+i, color);
    }

break;

case 'Z':

    for(int i=0;i<12;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+10-(i/2), y+i, color);
    }

break;

case '1':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+5, y+i, color);
    }

break;

case '2':

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=10;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

break;

case 'S':

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=10;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

break;

    case 'V':

    for(int i=0;i<15;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
        gbt_dibujar_pixel(x+12, y+i, color);
    }

    gbt_dibujar_pixel(x+1, y+15, color);
    gbt_dibujar_pixel(x+11, y+15, color);

    gbt_dibujar_pixel(x+2, y+16, color);
    gbt_dibujar_pixel(x+10, y+16, color);

    gbt_dibujar_pixel(x+3, y+17, color);
    gbt_dibujar_pixel(x+9, y+17, color);

    gbt_dibujar_pixel(x+4, y+18, color);
    gbt_dibujar_pixel(x+8, y+18, color);

    gbt_dibujar_pixel(x+5, y+19, color);
    gbt_dibujar_pixel(x+7, y+19, color);

    gbt_dibujar_pixel(x+6, y+20, color);

break;

    case '0':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

break;

    case '3':

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

break;


    case '4':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y+10, color);
    }

break;

    case '5':

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=10;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

break;

    case '6':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

    for(int i=10;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

break;

    case '7':

    for(int i=0;i<12;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
    }

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+10-(i/2), y+i, color);
    }

break;

    case '8':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

break;

    case '9':

    for(int i=0;i<20;i++)
    {
        gbt_dibujar_pixel(x+10, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x, y+i, color);
    }

    for(int i=0;i<10;i++)
    {
        gbt_dibujar_pixel(x+i, y, color);
        gbt_dibujar_pixel(x+i, y+10, color);
        gbt_dibujar_pixel(x+i, y+20, color);
    }

break;

    }



}


void dibujarTexto(
    int x,
    int y,
    char texto[],
    uint8_t color)
{
    int offset = 0;

    for (int i = 0; texto[i] != '\0'; i++)
    {
        dibujarLetra(
            x + offset,
            y,
            texto[i],
            color
        );

        offset += 14;
    }
}




