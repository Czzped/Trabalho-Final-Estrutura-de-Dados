#include "matchlist.h"
#include <stdlib.h>

typedef struct match_node MatchNode;

/* Nó da lista simplesmente encadeada de partidas. */
struct match_node {
    Match *match;
    MatchNode *next;
};

/* Mantém ponteiro para o último nó para garantir inserção ao final em O(1). */
struct matchlist {
    MatchNode *first;
    MatchNode *last;
    int size;
};

MatchList *ml_create(void) {
    MatchList *ml = malloc(sizeof(MatchList));
    if (ml == NULL) {
        return NULL;
    }

    ml->first = NULL;
    ml->last = NULL;
    ml->size = 0;

    return ml;
}

void ml_append(MatchList *ml, Match *m) {
    if (ml == NULL || m == NULL) {
        return;
    }

    MatchNode *new_node = malloc(sizeof(MatchNode));
    if (new_node == NULL) {
        return;
    }

    new_node->match = m;
    new_node->next = NULL;

    if (ml->last != NULL) {
        ml->last->next = new_node;
    } else {
        ml->first = new_node;
    }

    ml->last = new_node;
    ml->size++;
}

int ml_size(const MatchList *ml) {
    if (ml == NULL) {
        return 0;
    }
    return ml->size;
}

Match *ml_get(const MatchList *ml, int i) {
    if (ml == NULL || i < 0 || i >= ml->size) {
        return NULL;
    }

    MatchNode *curr = ml->first;
    for (int count = 0; count < i && curr != NULL; count++) {
        curr = curr->next;
    }

    return (curr != NULL) ? curr->match : NULL;
}

void ml_free(MatchList *ml) {
    if (ml == NULL) {
        return;
    }

    MatchNode *curr = ml->first;
    while (curr != NULL) {
        MatchNode *next = curr->next;
        match_free(curr->match);
        free(curr);
        curr = next;
    }

    free(ml);
}
