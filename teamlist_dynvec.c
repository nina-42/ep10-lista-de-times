#include "teamlist.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct teamlist {
    int size;       // Quantos times já foram inseridos.
    int capacity;   // Quantos ponteiros cabem no vetor alocado.
    Team **teams;   // Cada posição do vetor guarda um Team *.
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));
    if (tl == NULL) {
        fputs("Memoria insuficiente para criar o vetor.\n", stderr);
        exit(EXIT_FAILURE);
    }

    tl->size = 0;
    tl->capacity = 4;
    tl->teams = malloc(tl->capacity * sizeof(Team *));
    if (tl->teams == NULL) {
        free(tl);
        fputs("Memoria insuficiente para criar o vetor.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    if (tl->size == tl->capacity) {
        if (tl->capacity > INT_MAX / 2) {
            fputs("Capacidade maxima do vetor atingida.\n", stderr);
            exit(EXIT_FAILURE);
        }

        int new_capacity = 2 * tl->capacity;
        // Só substituímos o vetor original depois de confirmar a realocação.
        Team **new_teams = realloc(tl->teams, new_capacity * sizeof(Team *));
        if (new_teams == NULL) {
            fputs("Memoria insuficiente para ampliar o vetor.\n", stderr);
            exit(EXIT_FAILURE);
        }
        tl->teams = new_teams;
        tl->capacity = new_capacity;
    }

    tl->teams[tl->size] = t;
    tl->size++;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    return tl->teams[i];
}

void tl_free(TeamList *tl) {
    for (int i = 0; i < tl->size; i++) {
        team_free(tl->teams[i]);
    }
    free(tl->teams);
    free(tl);
}
