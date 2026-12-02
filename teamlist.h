#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

/* TAD que representa uma coleção de times via lista duplamente encadeada. */
typedef struct teamlist TeamList;

/* Cria uma lista de times vazia. */
TeamList *tl_create(void);

/* Insere um time ao final da lista em tempo O(1). */
void tl_append(TeamList *tl, Team *t);

/*
 * Insere um time mantendo a lista ordenada segundo team_compare().
 * Utilizada para construir a tabela de classificação sem algoritmo externo.
 */
void tl_insert_sorted(TeamList *tl, Team *t);

/* Retorna a quantidade de times na lista. */
int tl_size(const TeamList *tl);

/* Retorna o time na posição i (0-indexada) ou NULL se fora dos limites. */
Team *tl_get(const TeamList *tl, int i);

/* Busca um time pelo seu ID único; retorna NULL se não encontrado. */
Team *tl_find_by_id(const TeamList *tl, int id);

/* Libera a lista, todos os seus nós e todos os times armazenados. */
void tl_free(TeamList *tl);

/*
 * Libera apenas a estrutura da lista e seus nós, preservando os objetos Team.
 * Evita double-free quando duas listas compartilham os mesmos ponteiros de Team.
 */
void tl_free_shallow(TeamList *tl);

#endif
