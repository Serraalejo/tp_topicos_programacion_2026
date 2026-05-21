#include <stdio.h>

#include "save.h"
#include "tablero.h"

//deberia volver algun error si no lo puede guardar?
void guardarPartida(int** tablero, EstadoPartida estado)
{
    FILE* f = fopen("save.dat", "wb");

    if (!f)
        return;

    fwrite(&estado, sizeof(EstadoPartida), 1,f);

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

int cargarPartida(int** tablero, EstadoPartida* estado)
{
    FILE* f = fopen("save.dat", "rb");

    if (!f)
        return 0;

    fread(
        estado,
        sizeof(EstadoPartida),
        1,
        f
    );

    for (int i = 0; i < FILAS; i++)
    {
        fread(
            tablero[i],
            sizeof(int),
            COLUMNAS,
            f
        );
    }

    fclose(f);

    return 1;
}
