#include <stdio.h>
#include <stdlib.h>
#include "tablero.h"

// Crear tablero inicializado en 0
int** crearTablero(int filas, int columnas) {
    int** tablero = (int**) malloc(filas * sizeof(int*));

    if (!tablero) return NULL;

    for (int i = 0; i < filas; i++) {
        tablero[i] = (int*) calloc(columnas, sizeof(int)); //  CLAVE

        if (!tablero[i]) {
            for (int j = 0; j < i; j++) {
                free(tablero[j]);
            }
            free(tablero);
            return NULL;
        }
    }

    return tablero;
}

void inicializarTablero(
    int** tablero,
    int filas,
    int columnas)
{
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            tablero[i][j] = 0;
        }
    }
}

// Imprimir
void imprimirTablero(int** tablero, int filas, int columnas) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            printf("%d ", tablero[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Liberar memoria
void liberarTablero(int** tablero, int filas) {
    for (int i = 0; i < filas; i++) {
        free(tablero[i]);
    }
    free(tablero);
}

// Fila completa
int esFilaCompleta(int* fila, int columnas) {
    for (int j = 0; j < columnas; j++) {
        if (fila[j] == 0) return 0;
    }
    return 1;
}

// Eliminar fila con punteros
void eliminarFila(int** tablero, int fila, int filas, int columnas) {
    int* temp = tablero[fila];

    for (int i = fila; i > 0; i--)
        {
        tablero[i] = tablero[i - 1];
        }

    tablero[0] = temp;

    for (int j = 0; j < columnas; j++) {
        tablero[0][j] = 0;
    }
}

// Verificar filas
int verificarYEliminarFilas(int** tablero, int filas, int columnas)
{
    int eliminadas = 0;

    for (int i = 0; i < filas; i++)
    {
        if (esFilaCompleta(tablero[i], columnas))
        {
            eliminarFila(tablero, i, filas, columnas);

            eliminadas++;

            // revisar misma fila otra vez
            i--;
        }
    }

    return eliminadas;
}
