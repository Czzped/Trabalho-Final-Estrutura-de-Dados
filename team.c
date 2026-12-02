#include "team.h"
#include <stdlib.h>
#include <string.h>

/*
 * Estrutura interna (opaca) do TAD Team.
 * Saldo de gols e pontos ganhos não são armazenados para evitar
 * inconsistências; são calculados dinamicamente pelas funções do TAD.
 */
struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(Team));
    if (t == NULL) {
        return NULL;
    }

    t->id = id;
    if (name != NULL) {
        t->name = malloc(strlen(name) + 1);
        if (t->name == NULL) {
            free(t);
            return NULL;
        }
        strcpy(t->name, name);
    } else {
        t->name = NULL;
    }

    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;

    return t;
}

int team_id(const Team *t) {
    return t != NULL ? t->id : -1;
}

const char *team_name(const Team *t) {
    return t != NULL ? t->name : NULL;
}

int team_wins(const Team *t) {
    return t != NULL ? t->wins : 0;
}

int team_draws(const Team *t) {
    return t != NULL ? t->draws : 0;
}

int team_losses(const Team *t) {
    return t != NULL ? t->losses : 0;
}

int team_goals_scored(const Team *t) {
    return t != NULL ? t->goals_scored : 0;
}

int team_goals_conceded(const Team *t) {
    return t != NULL ? t->goals_conceded : 0;
}

int team_goal_diff(const Team *t) {
    if (t == NULL) {
        return 0;
    }
    return t->goals_scored - t->goals_conceded;
}

int team_points(const Team *t) {
    if (t == NULL) {
        return 0;
    }
    return 3 * t->wins + t->draws;
}

void team_register_match(Team *t, int goals_scored, int goals_conceded) {
    if (t == NULL) {
        return;
    }

    t->goals_scored += goals_scored;
    t->goals_conceded += goals_conceded;

    if (goals_scored > goals_conceded) {
        t->wins++;
    } else if (goals_scored == goals_conceded) {
        t->draws++;
    } else {
        t->losses++;
    }
}

int team_compare(const Team *a, const Team *b) {
    if (a == b) {
        return 0;
    }
    if (a == NULL) {
        return 1;
    }
    if (b == NULL) {
        return -1;
    }

    /* 1. Maior número de pontos ganhos (PG) */
    int pts_a = team_points(a);
    int pts_b = team_points(b);
    if (pts_a != pts_b) {
        return pts_b - pts_a;
    }

    /* 2. Maior número de vitórias (V) */
    if (a->wins != b->wins) {
        return b->wins - a->wins;
    }

    /* 3. Maior saldo de gols (S) */
    int diff_a = team_goal_diff(a);
    int diff_b = team_goal_diff(b);
    if (diff_a != diff_b) {
        return diff_b - diff_a;
    }

    /* 4. Maior número de gols marcados (GM) */
    if (a->goals_scored != b->goals_scored) {
        return b->goals_scored - a->goals_scored;
    }

    /* 5. Menor ID (ordem crescente) */
    return a->id - b->id;
}

void team_free(Team *t) {
    if (t == NULL) {
        return;
    }
    free(t->name);
    free(t);
}
