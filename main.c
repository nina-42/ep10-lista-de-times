#include "team.h"
#include "teamlist.h"
#include <stdio.h>

// %-15s pads to 15 bytes, not 15 visual columns: a name with an accent (e.g., "ESCorpiões")
// uses 2 bytes for "õ", so it comes out one column short. Returns how many UTF-8
// continuation bytes (always 10xxxxxx) s has, i.e., how many extra columns to pad.
static int utf8_continuation_bytes(const char *s) {
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        if ((*p & 0xC0) == 0x80)
            n++;
    return n;
}

int main(void) {
    FILE *arquivo = fopen("teams.csv", "r");
    if (arquivo == NULL) {
        fputs("Nao foi possivel abrir teams.csv.\n", stderr);
        return 1;
    }

    TeamList *lista = tl_create();
    char linha[100];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        int id;
        char nome[50];
        if (sscanf(linha, "%d,%49[^\r\n]", &id, nome) == 2) {
            Team *time = team_create(id, nome);
            tl_append(lista, time);
        }
    }
    fclose(arquivo);

    printf("ID  Time            V   E   D   GM  GS  S   PG\n");
    for (int i = 0; i < tl_size(lista); i++) {
        Team *time = tl_get(lista, i);
        int vitorias = team_wins(time);
        int empates = team_draws(time);
        int derrotas = team_losses(time);
        int gm = team_goals_scored(time);
        int gs = team_goals_conceded(time);
        int saldo = gm - gs;
        int pontos = 3 * vitorias + empates;

        printf("%-3d %-15s", team_id(time), team_name(time));
        for (int j = 0; j < utf8_continuation_bytes(team_name(time)); j++)
            putchar(' ');
        printf(" %-3d %-3d %-3d %-3d %-3d %-3d %-3d\n",
               vitorias, empates, derrotas, gm, gs, saldo, pontos);
    }

    tl_free(lista);
    return 0;
}
