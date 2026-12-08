#include "teamlist.h"
#include <stdio.h>
#include <stdlib.h>

struct node {
    Team *team;
    struct node *next;
    struct node *prev;
};

struct teamlist {
    struct node *first;
    struct node *last;
    int size;
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));
    if (tl == NULL) {
        fputs("Memoria insuficiente para criar a lista.\n", stderr);
        exit(EXIT_FAILURE);
    }

    tl->first = NULL;
    tl->last = NULL;
    tl->size = 0;
    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        fputs("Memoria insuficiente para criar o no.\n", stderr);
        exit(EXIT_FAILURE);
    }

    new_node->team = t;
    new_node->prev = tl->last;
    new_node->next = NULL;

    if (tl->last == NULL) {
        // Na primeira inserção, o novo nó também é o primeiro.
        tl->first = new_node;
    } else {
        tl->last->next = new_node;
    }
    tl->last = new_node;
    tl->size++;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    struct node *current = tl->first;
    for (int position = 0; position < i; position++) {
        current = current->next;
    }
    return current->team;
}

void tl_free(TeamList *tl) {
    struct node *current = tl->first;
    while (current != NULL) {
        // Guardamos o próximo nó antes de liberar o atual.
        struct node *next = current->next;
        team_free(current->team);
        free(current);
        current = next;
    }
    free(tl);
}
