#include "team.h"
#include "teamlist.h"
#include <stdio.h>
#include <stdlib.h>

// Conta quantos bytes de continuação UTF-8 (10xxxxxx) existem na string
static int utf8_extra_bytes(const char *s) {
    int extra = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (((unsigned char)s[i] & 0xC0) == 0x80) {
            extra++;
        }
    }
    return extra;
}

int main(void) {
    TeamList *tl = tl_create();

    FILE *f = fopen("teams.csv", "r");
    if (f == NULL) {
        perror("Erro ao abrir teams.csv");
        tl_free(tl);
        return 1;
    }

    int id;
    char name[50];
    while (fscanf(f, "%d,%49[^\r\n]", &id, name) == 2) {
        Team *t = team_create(id, name);
        tl_append(tl, t);
    }
    fclose(f);

    printf("%-4s %-15s %-3s %-3s %-3s %-3s %-3s %-3s %-3s\n",
           "ID", "Time", "V", "E", "D", "GM", "GS", "S", "PG");

    int n = tl_size(tl);
    for (int i = 0; i < n; i++) {
        Team *t = tl_get(tl, i);
        const char *tname = team_name(t);
        int v = team_wins(t);
        int e = team_draws(t);
        int d = team_losses(t);
        int gm = team_goals_scored(t);
        int gs = team_goals_conceded(t);
        int s = gm - gs;
        int pg = 3 * v + e;

        // Compensa bytes extras de caracteres acentuados (ex: 'õ' em ESCorpiões)
        int width = 15 + utf8_extra_bytes(tname);
        printf("%-4d %-*s %-3d %-3d %-3d %-3d %-3d %-3d %-3d\n",
               team_id(t), width, tname, v, e, d, gm, gs, s, pg);
    }

    tl_free(tl);
    return 0;
}