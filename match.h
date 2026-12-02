#ifndef MATCH_H
#define MATCH_H

/* TAD que representa uma partida disputada no campeonato. */
typedef struct match Match;

/* Cria uma partida com os campos lidos de partidas.csv. */
Match *match_create(int id, int team1_id, int team2_id,
                    int goals_team1, int goals_team2);

/* Funções de acesso aos campos da partida. */
int match_id(const Match *m);
int match_team1_id(const Match *m);
int match_team2_id(const Match *m);
int match_goals_team1(const Match *m);
int match_goals_team2(const Match *m);

/* Retorna a diferença absoluta de gols da partida (usada na maior goleada). */
int match_goal_diff(const Match *m);

/* Libera a memória alocada para a partida. */
void match_free(Match *m);

#endif
