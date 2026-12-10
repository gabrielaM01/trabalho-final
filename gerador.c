/* Gerador de dados ficticios: escreve em stdout um script de comandos para a central.
 * Uso: ./gerador N_INST N_EQUIPES N_CHAMADOS [SEMENTE] > teste.txt */
#include <stdio.h>
#include <stdlib.h>

static const char *PRIMEIROS[] = {"Ana", "Bruno", "Carla", "Diego", "Elisa", "Fabio", "Gabriela",
                                  "Hugo", "Iris", "Joao", "Karen", "Lucas", "Marina", "Nelson"};
static const char *SOBRENOMES[] = {"Silva", "Souza", "Pereira", "Costa", "Oliveira", "Lima",
                                   "Ribeiro", "Almeida", "Teixeira", "Fagundes", "Machado"};
static const char *ESSENCIAIS[] = {"Hospital Ficticio", "Bomba Dagua Municipal", "Semaforo Central",
                                   "Posto de Saude", "Estacao de Tratamento"};
static const char *CHAMADOS[] = {"fio", "poste", "transformador", "falta"};

static unsigned long uc_de(int i) { return 100000UL + 7UL * (unsigned long)i; }

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "Uso: %s N_INST N_EQUIPES N_CHAMADOS [SEMENTE]\n", argv[0]); return 1; }
    int ni = atoi(argv[1]), ne = atoi(argv[2]), nc = atoi(argv[3]);
    srand(argc > 4 ? (unsigned)atoi(argv[4]) : 42u);
    if (ni < 1 || ne < 1 || nc < 0) { fputs("Parametros invalidos.\n", stderr); return 1; }

    for (int i = 0; i < ni; i++) {
        int r = rand() % 100;
        if (r < 5)
            printf("inst_add %lu essencial %s %d\n", uc_de(i), ESSENCIAIS[rand() % 5], i);
        else {
            const char *tipo = r < 75 ? "residencial" : (r < 92 ? "comercial" : "industrial");
            printf("inst_add %lu %s %s %s\n", uc_de(i), tipo,
                   PRIMEIROS[rand() % 14], SOBRENOMES[rand() % 11]);
        }
    }
    for (int e = 1; e <= ne; e++)
        printf("equipe_add %s Equipe %02d\n", e <= (ne + 2) / 3 ? "linhaviva" : "rede", e);

    for (int c = 0; c < nc; c++) {
        unsigned long uc = uc_de(rand() % ni);
        int t = rand() % 100 < 15 ? 0 : 1 + rand() % 3;      /* ~15% fio caido */
        printf("abrir %lu %s\n", uc, CHAMADOS[t]);
        if (rand() % 100 < 8) printf("cancelar %lu\n", uc);
        if (rand() % 100 < 20) printf("abrir %lu falta\n", uc);   /* cliente liga de novo */
    }
    puts("pendentes");
    puts("proximo");
    puts("inst_cont");

    int rodadas = nc / ne + 2;
    for (int r = 0; r < rodadas; r++) {
        for (int e = 0; e < ne; e++) puts("despachar");
        if (r == 0) { puts("equipe_atend"); puts("equipe_disp"); }
        for (int e = 1; e <= ne; e++) printf("encerrar Equipe %02d\n", e);
    }
    puts("inst_cont");
    puts("hist");
    puts("hist_prox");
    puts("hist_prox");
    puts("hist_ant");
    puts("consulta_cancel");
    puts("consulta_equipe Equipe 01");
    printf("consulta_inst %lu\n", uc_de(0));
    puts("consulta_tipo fio");
    printf("equipe_uc %lu\n", uc_de(0));
    printf("inst_rem %lu\n", uc_de(ni - 1));
    puts("sair");
    return 0;
}
