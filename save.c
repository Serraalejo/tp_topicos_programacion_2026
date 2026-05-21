#include <stdio.h>

#include "save.h"
#include "tablero.h"

void guardarPartida(
    int** tablero,
    EstadoPartida estado)
{
    FILE* f = fopen("save.dat", "wb");

    if (!f)
        return;

    fwrite(
        &estado,
        sizeof(EstadoPartida),
        1,
        f
    );

    for (int i = 0; i < FILAS; i++)
    {
        fwrite(
            tablero[i],
            sizeof(int),
            COLUMNAS,
            f
        );
    }

    fclose(f);
}
