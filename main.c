#include "match.h"
#include "matchlist.h"
#include "team.h"
#include "teamlist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEAMS_FILE "times.csv"
#define MATCHES_FILE "partidas.csv"
#define OUTPUT_FILE "classificacao.csv"

/*
 * Conta os bytes de continuação UTF-8 (padrão binário 10xxxxxx) em uma string.
 * Como printf("%-Ns", ...) conta bytes e não caracteres visuais, caracteres
 * acentuados como "õ" em "ESCorpiões" ocupam 2 bytes e desalinham a coluna;
 * somar essa contagem à largura compensa exatamente a diferença visual.
 */
static int utf8_continuation_bytes(const char *s) {
    int count = 0;
    if (s == NULL) {
        return 0;
    }
    for (const unsigned char *p = (const unsigned char *)s; *p != '\0'; p++) {
        if ((*p & 0xC0) == 0x80) {
            count++;
        }
    }
    return count;
}

/* Carrega os times de times.csv, ignorando a primeira linha (cabeçalho). */
static TeamList *load_teams(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo '%s'.\n", filename);
        return NULL;
    }

    TeamList *teams = tl_create();
    if (teams == NULL) {
        fclose(f);
        return NULL;
    }

    char line[256];
    /* Ignora a linha de cabeçalho. */
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return teams;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        int id;
        char name[128];
        if (sscanf(line, "%d,%127[^\r\n]", &id, name) == 2) {
            Team *t = team_create(id, name);
            if (t != NULL) {
                tl_append(teams, t);
            }
        }
    }

    fclose(f);
    return teams;
}

/* Carrega as partidas de partidas.csv, ignorando a primeira linha (cabeçalho). */
static MatchList *load_matches(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo '%s'.\n", filename);
        return NULL;
    }

    MatchList *matches = ml_create();
    if (matches == NULL) {
        fclose(f);
        return NULL;
    }

    char line[256];
    /* Ignora a linha de cabeçalho. */
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return matches;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        int id, t1, t2, g1, g2;
        if (sscanf(line, "%d,%d,%d,%d,%d", &id, &t1, &t2, &g1, &g2) == 5) {
            Match *m = match_create(id, t1, t2, g1, g2);
            if (m != NULL) {
                ml_append(matches, m);
            }
        }
    }

    fclose(f);
    return matches;
}

/*
 * Etapa de Apuração: percorre todas as partidas carregadas e atualiza
 * as estatísticas de cada um dos dois times envolvidos.
 */
static void process_matches(TeamList *teams, const MatchList *matches) {
    int n_matches = ml_size(matches);
    for (int i = 0; i < n_matches; i++) {
        Match *m = ml_get(matches, i);
        Team *t1 = tl_find_by_id(teams, match_team1_id(m));
        Team *t2 = tl_find_by_id(teams, match_team2_id(m));

        if (t1 != NULL && t2 != NULL) {
            team_register_match(t1, match_goals_team1(m), match_goals_team2(m));
            team_register_match(t2, match_goals_team2(m), match_goals_team1(m));
        }
    }
}

/*
 * Etapa de Classificação: constrói uma nova TeamList ordenada usando
 * inserção ordenada. Os ponteiros de Team são compartilhados com a lista
 * original, devendo ser liberados apenas uma vez (via tl_free_shallow aqui).
 */
static TeamList *build_standings(const TeamList *teams) {
    TeamList *standings = tl_create();
    if (standings == NULL) {
        return NULL;
    }

    int n_teams = tl_size(teams);
    for (int i = 0; i < n_teams; i++) {
        Team *t = tl_get(teams, i);
        if (t != NULL) {
            tl_insert_sorted(standings, t);
        }
    }

    return standings;
}

/* Imprime a tabela de classificação alinhada na saída padrão. */
static void print_standings(const TeamList *standings) {
    printf("%-4s%-3s%-16s%-3s%-3s%-3s%-4s%-4s%-4s%s\n",
           "Pos", "ID", "Time", "V", "E", "D", "GM", "GS", "S", "PG");

    int n = tl_size(standings);
    for (int i = 0; i < n; i++) {
        Team *t = tl_get(standings, i);
        if (t == NULL) {
            continue;
        }

        const char *name = team_name(t);
        int name_width = 16 + utf8_continuation_bytes(name);

        printf("%-4d%-3d%-*s%-3d%-3d%-3d%-4d%-4d%-4d%d\n",
               i + 1,
               team_id(t),
               name_width, name,
               team_wins(t),
               team_draws(t),
               team_losses(t),
               team_goals_scored(t),
               team_goals_conceded(t),
               team_goal_diff(t),
               team_points(t));
    }
}

/* Imprime o resumo do campeonato conforme a quantidade de partidas disputadas. */
static void print_summary(const TeamList *standings, const MatchList *matches,
                          int total_matches) {
    int played = ml_size(matches);

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", played, total_matches);

    if (played == 0) {
        printf("Nenhuma partida foi disputada ainda.\n");
        return;
    }

    int n_teams = tl_size(standings);
    if (n_teams == 0) {
        return;
    }

    /* Líder ou Campeão: primeiro colocado da classificação. */
    Team *leader = tl_get(standings, 0);
    int leader_pts = team_points(leader);
    const char *title = (played >= total_matches) ? "Campeão" : "Líder";
    printf("%s: %s (%d %s)\n",
           title,
           team_name(leader),
           leader_pts,
           leader_pts == 1 ? "ponto" : "pontos");

    /*
     * Melhor ataque e melhor defesa: como 'standings' já está ordenada pela
     * classificação, usar comparação estrita (> / <) garante que em caso de
     * empate prevaleça o time mais bem classificado.
     */
    Team *best_attack = leader;
    Team *best_defense = leader;
    for (int i = 1; i < n_teams; i++) {
        Team *t = tl_get(standings, i);
        if (team_goals_scored(t) > team_goals_scored(best_attack)) {
            best_attack = t;
        }
        if (team_goals_conceded(t) < team_goals_conceded(best_defense)) {
            best_defense = t;
        }
    }

    printf("Melhor ataque: %s (%d gols marcados)\n",
           team_name(best_attack), team_goals_scored(best_attack));
    printf("Melhor defesa: %s (%d gols sofridos)\n",
           team_name(best_defense), team_goals_conceded(best_defense));

    /*
     * Maior goleada: percorre as partidas na ordem do arquivo e atualiza
     * apenas em diferença estritamente maior (>), preservando a primeira
     * partida do arquivo em caso de empate.
     */
    Match *biggest = ml_get(matches, 0);
    for (int i = 1; i < played; i++) {
        Match *m = ml_get(matches, i);
        if (match_goal_diff(m) > match_goal_diff(biggest)) {
            biggest = m;
        }
    }

    Team *t1 = tl_find_by_id(standings, match_team1_id(biggest));
    Team *t2 = tl_find_by_id(standings, match_team2_id(biggest));
    if (t1 != NULL && t2 != NULL) {
        printf("Maior goleada: %s %d x %d %s\n",
               team_name(t1),
               match_goals_team1(biggest),
               match_goals_team2(biggest),
               team_name(t2));
    }
}

/* Grava a tabela de classificação ordenada em classificacao.csv. */
static int save_standings_csv(const char *filename, const TeamList *standings) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        fprintf(stderr, "Erro ao criar o arquivo '%s'.\n", filename);
        return 0;
    }

    fprintf(f, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");

    int n = tl_size(standings);
    for (int i = 0; i < n; i++) {
        Team *t = tl_get(standings, i);
        if (t == NULL) {
            continue;
        }

        fprintf(f, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                i + 1,
                team_id(t),
                team_name(t),
                team_wins(t),
                team_draws(t),
                team_losses(t),
                team_goals_scored(t),
                team_goals_conceded(t),
                team_goal_diff(t),
                team_points(t));
    }

    fclose(f);
    return 1;
}

int main(void) {
    /* 1. Carga dos dados a partir dos arquivos CSV. */
    TeamList *teams = load_teams(TEAMS_FILE);
    if (teams == NULL) {
        return 1;
    }

    MatchList *matches = load_matches(MATCHES_FILE);
    if (matches == NULL) {
        tl_free(teams);
        return 1;
    }

    /* 2. Apuração das estatísticas de cada time. */
    process_matches(teams, matches);

    /* 3. Classificação dos times pelos critérios de desempate. */
    TeamList *standings = build_standings(teams);
    if (standings == NULL) {
        ml_free(matches);
        tl_free(teams);
        return 1;
    }

    /* Turno único de pontos corridos: N * (N - 1) / 2 partidas (45 para 10 times). */
    int n_teams = tl_size(teams);
    int total_matches = (n_teams * (n_teams - 1)) / 2;

    /* 4. Relatório: tabela, resumo e gravação em classificacao.csv. */
    print_standings(standings);
    print_summary(standings, matches, total_matches);
    save_standings_csv(OUTPUT_FILE, standings);

    /* Libera toda a memória sem double-free nos objetos Team. */
    tl_free_shallow(standings);
    tl_free(teams);
    ml_free(matches);

    return 0;
}
