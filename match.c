#include "match.h"
#include <stdlib.h>

/* Estrutura interna (opaca) do TAD Match. */
struct match {
    int id;
    int team1_id;
    int team2_id;
    int goals_team1;
    int goals_team2;
};

Match *match_create(int id, int team1_id, int team2_id,
                    int goals_team1, int goals_team2) {
    Match *m = malloc(sizeof(Match));
    if (m == NULL) {
        return NULL;
    }

    m->id = id;
    m->team1_id = team1_id;
    m->team2_id = team2_id;
    m->goals_team1 = goals_team1;
    m->goals_team2 = goals_team2;

    return m;
}

int match_id(const Match *m) {
    return m != NULL ? m->id : -1;
}

int match_team1_id(const Match *m) {
    return m != NULL ? m->team1_id : -1;
}

int match_team2_id(const Match *m) {
    return m != NULL ? m->team2_id : -1;
}

int match_goals_team1(const Match *m) {
    return m != NULL ? m->goals_team1 : 0;
}

int match_goals_team2(const Match *m) {
    return m != NULL ? m->goals_team2 : 0;
}

int match_goal_diff(const Match *m) {
    if (m == NULL) {
        return 0;
    }
    int diff = m->goals_team1 - m->goals_team2;
    return diff >= 0 ? diff : -diff;
}

void match_free(Match *m) {
    free(m);
}
