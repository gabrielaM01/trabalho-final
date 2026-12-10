#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "central.h"

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) *--e = '\0';
    return s;
}

/* le um numero no inicio de a; *resto aponta para o que sobrou */
static int le_uc(char *a, unsigned long *uc, char **resto) {
    int off = 0;
    if (sscanf(a, "%lu%n", uc, &off) != 1) return 0;
    *resto = trim(a + off);
    return 1;
}
/* le uma palavra no inicio de a */
static int le_palavra(char *a, char *dst, size_t tam, char **resto) {
    int off = 0;
    char fmt[16];
    snprintf(fmt, sizeof fmt, "%%%zus%%n", tam - 1);
    if (sscanf(a, fmt, dst, &off) != 1) return 0;
    *resto = trim(a + off);
    return 1;
}

static void ajuda(void) {
    puts("Comandos (tipos: inst=residencial|comercial|industrial|essencial,\n"
         "          equipe=linhaviva|rede, chamado=fio|poste|transformador|falta):\n"
         "  inst_add UC TIPO NOME...      inst_upd UC TIPO NOME...   inst_rem UC\n"
         "  inst_get UC   inst_sem   inst_cont   inst_tipo TIPO\n"
         "  equipe_add TIPO NOME...   equipe_list   equipe_disp   equipe_atend\n"
         "  equipe_get NOME...   equipe_uc UC\n"
         "  abrir UC TIPO   cancelar UC   proximo   pendentes\n"
         "  despachar   encerrar NOME_EQUIPE...\n"
         "  hist (1a pagina)   hist_prox   hist_ant\n"
         "  consulta_equipe NOME...   consulta_inst UC   consulta_cancel   consulta_tipo TIPO\n"
         "  ajuda   sair");
}

int main(void) {
    Sistema *s = sistema_criar();
    if (!s) { fputs("Sem memoria.\n", stderr); return 1; }
    puts("Central de Despacho da Rede Eletrica. Digite 'ajuda' para ver os comandos.");

    char linha[512];
    while (fgets(linha, sizeof linha, stdin)) {
        char *p = trim(linha);
        if (!*p || *p == '#') continue;
        char cmd[32], *args;
        if (!le_palavra(p, cmd, sizeof cmd, &args)) continue;

        unsigned long uc;
        char pal[32], *resto;

        if (str_igual(cmd, "sair")) break;
        else if (str_igual(cmd, "ajuda")) ajuda();
        else if (str_igual(cmd, "inst_add") || str_igual(cmd, "inst_upd")) {
            int t;
            if (!le_uc(args, &uc, &resto) || !le_palavra(resto, pal, sizeof pal, &resto)
                || (t = parse_tipo_inst(pal)) < 0 || !*resto)
                puts("Uso: inst_add|inst_upd UC TIPO NOME...");
            else if (str_igual(cmd, "inst_add")) inst_cadastrar(s, uc, resto, (TipoInst)t);
            else inst_atualizar(s, uc, resto, (TipoInst)t);
        }
        else if (str_igual(cmd, "inst_rem")) {
            if (le_uc(args, &uc, &resto)) inst_remover(s, uc); else puts("Uso: inst_rem UC");
        }
        else if (str_igual(cmd, "inst_get")) {
            if (le_uc(args, &uc, &resto)) inst_consultar(s, uc); else puts("Uso: inst_get UC");
        }
        else if (str_igual(cmd, "inst_sem")) inst_listar_sem_energia(s);
        else if (str_igual(cmd, "inst_cont")) inst_contar_sem_energia(s);
        else if (str_igual(cmd, "inst_tipo")) {
            int t = parse_tipo_inst(args);
            if (t < 0) puts("Uso: inst_tipo residencial|comercial|industrial|essencial");
            else inst_listar_tipo(s, (TipoInst)t);
        }
        else if (str_igual(cmd, "equipe_add")) {
            int t;
            if (!le_palavra(args, pal, sizeof pal, &resto) || (t = parse_tipo_equipe(pal)) < 0 || !*resto)
                puts("Uso: equipe_add linhaviva|rede NOME...");
            else equipe_cadastrar(s, resto, (TipoEquipe)t);
        }
        else if (str_igual(cmd, "equipe_list")) { puts("Equipes:"); eq_listar(&s->eqs, -1); }
        else if (str_igual(cmd, "equipe_disp")) { puts("Equipes disponiveis:"); eq_listar(&s->eqs, EQ_DISPONIVEL); }
        else if (str_igual(cmd, "equipe_atend")) { puts("Equipes em atendimento:"); eq_listar(&s->eqs, EQ_EM_ATENDIMENTO); }
        else if (str_igual(cmd, "equipe_get")) equipe_consultar(s, args);
        else if (str_igual(cmd, "equipe_uc")) {
            if (le_uc(args, &uc, &resto)) equipe_da_instalacao(s, uc); else puts("Uso: equipe_uc UC");
        }
        else if (str_igual(cmd, "abrir")) {
            int t;
            if (!le_uc(args, &uc, &resto) || !le_palavra(resto, pal, sizeof pal, &resto)
                || (t = parse_tipo_chamado(pal)) < 0)
                puts("Uso: abrir UC fio|poste|transformador|falta");
            else chamado_abrir(s, uc, (TipoChamado)t);
        }
        else if (str_igual(cmd, "cancelar")) {
            if (le_uc(args, &uc, &resto)) chamado_cancelar(s, uc); else puts("Uso: cancelar UC");
        }
        else if (str_igual(cmd, "proximo")) chamado_proximo(s);
        else if (str_igual(cmd, "pendentes")) chamado_pendentes(s);
        else if (str_igual(cmd, "despachar")) despachar(s);
        else if (str_igual(cmd, "encerrar")) encerrar(s, args);
        else if (str_igual(cmd, "hist")) { hist_primeira_pagina(&s->hist); hist_mostrar(&s->hist); }
        else if (str_igual(cmd, "hist_prox")) hist_avancar(&s->hist);
        else if (str_igual(cmd, "hist_ant")) hist_voltar(&s->hist);
        else if (str_igual(cmd, "consulta_equipe")) consulta_por_equipe(s, args);
        else if (str_igual(cmd, "consulta_inst")) {
            if (le_uc(args, &uc, &resto)) consulta_por_instalacao(s, uc); else puts("Uso: consulta_inst UC");
        }
        else if (str_igual(cmd, "consulta_cancel")) consulta_cancelados(s);
        else if (str_igual(cmd, "consulta_tipo")) {
            int t = parse_tipo_chamado(args);
            if (t < 0) puts("Uso: consulta_tipo fio|poste|transformador|falta");
            else consulta_por_tipo(s, (TipoChamado)t);
        }
        else puts("Comando desconhecido. Digite 'ajuda'.");
    }

    sistema_destruir(s);
    return 0;
}
