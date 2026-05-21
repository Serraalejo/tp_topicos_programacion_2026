#include <stdio.h>
#include <string.h>

#include "ranking.h"
#include "render.h"

void guardarRanking(
    char nombre[],
    int score)
{
    FILE* f = fopen(
        "ranking.dat",
        "ab"
    );

    if (!f)
        return;

    Ranking r;

    strcpy(r.nombre, nombre);

    r.score = score;

    fwrite(
        &r,
        sizeof(Ranking),
        1,
        f
    );

    fclose(f);
}

void mostrarRanking()
{
    FILE* f = fopen(
        "ranking.dat",
        "rb"
    );

    if (!f)
        return;

    Ranking r;

    int y = 50;

    while (fread(
        &r,
        sizeof(Ranking),
        1,
        f))
    {
        char texto[50];

        sprintf(
            texto,
            "%s - %d",
            r.nombre,
            r.score
        );

        dibujarTexto(
            50,
            y,
            texto,
            15
        );

        y += 30;
    }

    fclose(f);
}
