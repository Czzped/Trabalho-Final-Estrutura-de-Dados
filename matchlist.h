#ifndef MATCHLIST_H
#define MATCHLIST_H

#include "match.h"

/* TAD que representa uma coleção de partidas via lista encadeada. */
typedef struct matchlist MatchList;

/* Cria uma lista de partidas vazia. */
MatchList *ml_create(void);

/* Insere uma partida ao final da lista, preservando a ordem do arquivo. */
void ml_append(MatchList *ml, Match *m);

/* Retorna a quantidade de partidas armazenadas. */
int ml_size(const MatchList *ml);

/* Retorna a partida na posição i (0-indexada) ou NULL se fora dos limites. */
Match *ml_get(const MatchList *ml, int i);

/* Libera a lista, seus nós e todas as partidas armazenadas. */
void ml_free(MatchList *ml);

#endif
