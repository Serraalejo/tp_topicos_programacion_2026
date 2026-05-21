#include "render.h"
#include "GBT/gbt.h"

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
void dibujarTablero(int** tablero, Tetromino actual, Tetromino siguiente, int pausa)
{
    // limpiar pantalla
    gbt_borrar_backbuffer(NEGRO);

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

    int offsetX = 250;
    int offsetY = 50;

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


    // mostrar pantalla
    gbt_volcar_backbuffer();

}

