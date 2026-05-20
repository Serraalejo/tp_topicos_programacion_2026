#ifndef TABLERO_H_INCLUDED
#define TABLERO_H_INCLUDED

#define FILAS 20
#define COLUMNAS 10


int** crearTablero(int filas, int columnas);
void liberarTablero(int** tablero, int filas);
void inicializarTablero(int** tablero, int filas, int columnas);
void imprimirTablero(int** tablero, int filas, int columnas);

int esFilaCompleta(int* fila, int columnas);
void eliminarFila(int** tablero, int fila, int filas, int columnas);
int verificarYEliminarFilas(int** tablero, int filas, int columnas);

#endif // TABLERO_H_INCLUDED
