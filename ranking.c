#include <stdio.h>
#include <string.h>

#include "ranking.h"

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
