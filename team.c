#include "team.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct team {
    int id;
    char name[50];  // Mesmo tamanho do vetor usado na leitura pelo main.c.
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(Team));
    if (t == NULL) {
        fputs("Memoria insuficiente para criar o time.\n", stderr);
        exit(EXIT_FAILURE);
    }

    // Cada time guarda sua cópia do nome lido do arquivo.
    if (strlen(name) >= sizeof(t->name)) {
        free(t);
        fputs("Nome de time muito longo.\n", stderr);
        exit(EXIT_FAILURE);
    }
    t->id = id;
    strcpy(t->name, name);

    // No cadastro, o time ainda não disputou partidas.
    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

int team_id(Team *t) {
    return t->id;
}

const char *team_name(Team *t) {
    return t->name;
}

int team_wins(Team *t) {
    return t->wins;
}

int team_draws(Team *t) {
    return t->draws;
}

int team_losses(Team *t) {
    return t->losses;
}

int team_goals_scored(Team *t) {
    return t->goals_scored;
}

int team_goals_conceded(Team *t) {
    return t->goals_conceded;
}

void team_free(Team *t) {
    free(t);
}
