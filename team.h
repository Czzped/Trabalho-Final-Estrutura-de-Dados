#ifndef TEAM_H
#define TEAM_H

/* TAD que representa um time do campeonato e suas estatísticas apuradas. */
typedef struct team Team;

/* Cria e inicializa um time com estatísticas zeradas. */
Team *team_create(int id, const char *name);

/* Funções de acesso aos campos básicos e estatísticas armazenadas. */
int team_id(const Team *t);
const char *team_name(const Team *t);
int team_wins(const Team *t);
int team_draws(const Team *t);
int team_losses(const Team *t);
int team_goals_scored(const Team *t);
int team_goals_conceded(const Team *t);

/* Estatísticas derivadas: sempre calculadas sob demanda, nunca armazenadas. */
int team_goal_diff(const Team *t);
int team_points(const Team *t);

/* Registra o resultado de uma partida para o time (gols pró e gols contra). */
void team_register_match(Team *t, int goals_scored, int goals_conceded);

/*
 * Compara dois times segundo os critérios oficiais de classificação:
 * 1) maior PG, 2) maior V, 3) maior S, 4) maior GM, 5) menor ID.
 * Retorna < 0 se 'a' fica à frente de 'b', > 0 se 'b' fica à frente de 'a',
 * ou 0 se empatarem em todos os critérios.
 */
int team_compare(const Team *a, const Team *b);

/* Libera toda a memória alocada pelo time. */
void team_free(Team *t);

#endif
