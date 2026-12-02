#include "teamlist.h"
#include <stdlib.h>

typedef struct node Node;

/* Nó da lista duplamente encadeada de times. */
struct node {
    Team *team;
    Node *prev;
    Node *next;
};

/* Cabeçalho da lista, mantendo ponteiros para início, fim e tamanho. */
struct teamlist {
    Node *first;
    Node *last;
    int size;
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));
    if (tl == NULL) {
        return NULL;
    }

    tl->first = NULL;
    tl->last = NULL;
    tl->size = 0;

    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL) {
        return;
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }

    new_node->team = t;
    new_node->next = NULL;
    new_node->prev = tl->last;

    if (tl->last != NULL) {
        tl->last->next = new_node;
    } else {
        tl->first = new_node;
    }

    tl->last = new_node;
    tl->size++;
}

void tl_insert_sorted(TeamList *tl, Team *t) {
    if (tl == NULL || t == NULL) {
        return;
    }

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }
    new_node->team = t;

    /*
     * Avança até encontrar o primeiro nó que deve ficar atrás de 't'.
     * Se curr chegar a NULL, 't' deve ser inserido no final da lista.
     */
    Node *curr = tl->first;
    while (curr != NULL && team_compare(curr->team, t) <= 0) {
        curr = curr->next;
    }

    if (curr == NULL) {
        /* Inserção no final (inclui o caso de lista vazia). */
        new_node->prev = tl->last;
        new_node->next = NULL;
        if (tl->last != NULL) {
            tl->last->next = new_node;
        } else {
            tl->first = new_node;
        }
        tl->last = new_node;
    } else {
        /* Inserção antes de 'curr' (no início ou no meio da lista). */
        new_node->next = curr;
        new_node->prev = curr->prev;
        if (curr->prev != NULL) {
            curr->prev->next = new_node;
        } else {
            tl->first = new_node;
        }
        curr->prev = new_node;
    }

    tl->size++;
}

int tl_size(const TeamList *tl) {
    if (tl == NULL) {
        return 0;
    }
    return tl->size;
}

Team *tl_get(const TeamList *tl, int i) {
    if (tl == NULL || i < 0 || i >= tl->size) {
        return NULL;
    }

    /* Aproveita o encadeamento duplo para percorrer a partir da ponta mais próxima. */
    Node *curr;
    if (i < tl->size / 2) {
        curr = tl->first;
        for (int count = 0; count < i && curr != NULL; count++) {
            curr = curr->next;
        }
    } else {
        curr = tl->last;
        for (int count = tl->size - 1; count > i && curr != NULL; count--) {
            curr = curr->prev;
        }
    }

    return (curr != NULL) ? curr->team : NULL;
}

Team *tl_find_by_id(const TeamList *tl, int id) {
    if (tl == NULL) {
        return NULL;
    }

    Node *curr = tl->first;
    while (curr != NULL) {
        if (team_id(curr->team) == id) {
            return curr->team;
        }
        curr = curr->next;
    }

    return NULL;
}

void tl_free(TeamList *tl) {
    if (tl == NULL) {
        return;
    }

    Node *curr = tl->first;
    while (curr != NULL) {
        Node *next = curr->next;
        team_free(curr->team);
        free(curr);
        curr = next;
    }

    free(tl);
}

void tl_free_shallow(TeamList *tl) {
    if (tl == NULL) {
        return;
    }

    Node *curr = tl->first;
    while (curr != NULL) {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }

    free(tl);
}
