#include "teamlist.h"
#include <stdlib.h>

typedef struct node ListNode;

struct node {
    Team *info;
    ListNode *next;
    ListNode *prev;
};

struct teamlist {
    ListNode *first;
    ListNode *last;
    int count;
};

TeamList *tl_create(void) {
    TeamList *tl = (TeamList *)malloc(sizeof(TeamList));
    tl->first = NULL;
    tl->last = NULL;
    tl->count = 0;
    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    node->info = t;
    node->next = NULL;
    node->prev = tl->last;

    if (tl->last != NULL)
        tl->last->next = node;
    else
        tl->first = node;

    tl->last = node;
    tl->count++;
}

int tl_size(TeamList *tl) {
    return tl->count;
}

Team *tl_get(TeamList *tl, int i) {
    ListNode *p = tl->first;
    for (int k = 0; k < i; k++) {
        p = p->next;
    }
    return p->info;
}

void tl_free(TeamList *tl) {
    ListNode *p = tl->first;
    while (p != NULL) {
        ListNode *t = p->next;
        team_free(p->info);
        free(p);
        p = t;
    }
    free(tl);
}