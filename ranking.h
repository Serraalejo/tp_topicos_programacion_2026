#ifndef RANKING_H_INCLUDED
#define RANKING_H_INCLUDED

typedef struct {

    char nombre[20];
    int score;

} Ranking;

void guardarRanking(
    char nombre[],
    int score
);

void mostrarRanking();


#endif // RANKING_H_INCLUDED
