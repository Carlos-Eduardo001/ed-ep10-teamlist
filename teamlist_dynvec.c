#include "teamlist.h"
#include <stdlib.h>

#define INITIAL_CAPACITY 4

struct teamlist {
    Team **data;
    int size;
    int capacity;
};

TeamList *tl_create(void) {
    TeamList *tl = (TeamList *)malloc(sizeof(TeamList));
    tl->capacity = INITIAL_CAPACITY;
    tl->size = 0;
    tl->data = (Team **)malloc(tl->capacity * sizeof(Team *));
    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    if (tl->size == tl->capacity) {
        tl->capacity *= 2;
        tl->data = (Team **)realloc(tl->data, tl->capacity * sizeof(Team *));
    }
    tl->data[tl->size] = t;
    tl->size++;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    return tl->data[i];
}

void tl_free(TeamList *tl) {
    // Libera cada time guardado antes de liberar o vetor e a estrutura
    for (int i = 0; i < tl->size; i++) {
        team_free(tl->data[i]);
    }
    free(tl->data);
    free(tl);
}