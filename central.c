#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "central.h"

Sistema *sistema_criar(void) {
    Sistema *s = calloc(1, sizeof *s);
    if (!s) return NULL;
    s->reg = reg_criar();
    if (!s->reg) { free(s); return NULL; }
    central_iniciar(&s->central);
    eq_iniciar(&s->eqs);
    hist_iniciar(&s->hist);
    return s;
}

void sistema_destruir(Sistema *s) {
    if (!s) return;
    reg_destruir(s->reg);
    central_destruir(&s->central);
    hist_destruir(&s->hist);
    eq_destruir(&s->eqs);
    free(s);
}

/* ================= Modulo 1 ================= */
static void imprimir_inst(const Instalacao *in) {
    printf("  UC %lu | %s | %s | %s\n", in->uc, in->titular,
           nome_tipo_inst(in->tipo), nome_status_inst(in->status));
}

void inst_cadastrar(Sistema *s, unsigned long uc, const char *nome, TipoInst t) {
    Instalacao *in = calloc(1, sizeof *in);
    if (!in) { puts("Erro: memoria insuficiente."); return; }
    in->uc = uc;
    snprintf(in->titular, TAM_NOME, "%s", nome);
    in->tipo = t;
    in->status = ST_COM_ENERGIA;
    if (!reg_inserir(s->reg, in)) {
        free(in);
        printf("Erro: UC %lu ja cadastrada.\n", uc);
        return;
    }
    printf("Instalacao %lu cadastrada.\n", uc);
}

void inst_atualizar(Sistema *s, unsigned long uc, const char *nome, TipoInst t) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("Erro: UC %lu nao encontrada.\n", uc); return; }
    snprintf(in->titular, TAM_NOME, "%s", nome);
    in->tipo = t;
    printf("Instalacao %lu atualizada.\n", uc);
}

void inst_remover(Sistema *s, unsigned long uc) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("Erro: UC %lu nao encontrada.\n", uc); return; }
    if (in->ativo) {
        printf("Erro: UC %lu possui chamado em andamento; nao pode ser removida.\n", uc);
        return;
    }
    free(reg_remover(s->reg, uc));
    printf("Instalacao %lu removida.\n", uc);
}

void inst_consultar(Sistema *s, unsigned long uc) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("UC %lu nao encontrada.\n", uc); return; }
    imprimir_inst(in);
}

static void cb_sem_energia(Instalacao *in, void *ctx) {
    if (in->status == ST_SEM_ENERGIA) { imprimir_inst(in); (*(size_t *)ctx)++; }
}
static void cb_tipo(Instalacao *in, void *ctx) {
    if (in->tipo == *(TipoInst *)ctx) imprimir_inst(in);
}

void inst_listar_sem_energia(Sistema *s) {
    size_t c = 0;
    puts("Instalacoes sem energia:");
    reg_percorrer(s->reg, cb_sem_energia, &c);
    if (!c) puts("  (nenhuma)");
}
void inst_contar_sem_energia(Sistema *s) {
    printf("Instalacoes sem energia: %zu de %zu\n", s->reg->sem_energia, s->reg->n);
}
void inst_listar_tipo(Sistema *s, TipoInst t) {
    printf("Instalacoes do tipo %s:\n", nome_tipo_inst(t));
    reg_percorrer(s->reg, cb_tipo, &t);
}

/* ================= Modulo 2 ================= */
void chamado_abrir(Sistema *s, unsigned long uc, TipoChamado t) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("Erro: UC %lu nao cadastrada.\n", uc); return; }
    if (in->ativo) {
        printf("A solicitacao da UC %lu ja foi aberta (%s). Nenhum chamado duplicado foi criado.\n",
               uc, nome_status_chamado(in->ativo->status));
        return;
    }
    Chamado *c = calloc(1, sizeof *c);
    if (!c) { puts("Erro: memoria insuficiente."); return; }
    c->uc = uc;
    c->tipo = t;
    c->urgencia = (t == CH_FIO_CAIDO) ? 1 : (in->tipo == INST_ESSENCIAL ? 2 : 3);
    c->status = CH_ABERTO;
    in->ativo = c;
    reg_definir_status(s->reg, in, ST_SEM_ENERGIA);
    central_inserir(&s->central, c);
    printf("Chamado aberto para a UC %lu (urgencia %d - %s).\n", uc, c->urgencia, nome_urgencia(c->urgencia));
}

void chamado_cancelar(Sistema *s, unsigned long uc) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("Erro: UC %lu nao cadastrada.\n", uc); return; }
    Chamado *c = in->ativo;
    if (!c) { printf("Erro: UC %lu nao possui chamado em andamento.\n", uc); return; }
    if (c->status != CH_ABERTO) {
        printf("Erro: chamado da UC %lu ja esta em atendimento; use 'encerrar'.\n", uc);
        return;
    }
    central_remover(&s->central, c);
    c->status = CH_CANCELADO;
    in->ativo = NULL;
    reg_definir_status(s->reg, in, ST_COM_ENERGIA);
    hist_inserir(&s->hist, c);
    printf("Chamado da UC %lu cancelado e enviado ao historico.\n", uc);
}

void chamado_proximo(Sistema *s) {
    Chamado *c = central_proximo(&s->central);
    if (!c) { puts("Nenhum chamado pendente."); return; }
    printf("Proximo chamado: "); chamado_imprimir(c);
}
void chamado_pendentes(Sistema *s) { central_listar(&s->central); }

/* ================= Modulo 3 ================= */
void equipe_cadastrar(Sistema *s, const char *nome, TipoEquipe t) {
    Equipe *e = calloc(1, sizeof *e);
    if (!e) { puts("Erro: memoria insuficiente."); return; }
    snprintf(e->nome, TAM_NOME, "%s", nome);
    e->tipo = t;
    e->status = EQ_DISPONIVEL;
    if (!eq_cadastrar(&s->eqs, e)) {
        free(e);
        printf("Erro: equipe '%s' ja cadastrada.\n", nome);
        return;
    }
    printf("Equipe '%s' cadastrada (%s).\n", nome, nome_tipo_equipe(t));
}

void equipe_consultar(Sistema *s, const char *nome) {
    Equipe *e = eq_buscar(&s->eqs, nome);
    if (!e) { printf("Equipe '%s' nao encontrada.\n", nome); return; }
    printf("  %s | %s | %s", e->nome, nome_tipo_equipe(e->tipo), nome_status_equipe(e->status));
    if (e->chamado) printf(" | atende UC %lu", e->chamado->uc);
    putchar('\n');
}

void equipe_da_instalacao(Sistema *s, unsigned long uc) {
    Instalacao *in = reg_buscar(s->reg, uc);
    if (!in) { printf("UC %lu nao encontrada.\n", uc); return; }
    if (!in->ativo) { printf("UC %lu nao possui chamado em andamento.\n", uc); return; }
    if (in->ativo->status == CH_ABERTO) printf("Chamado da UC %lu aguarda despacho.\n", uc);
    else printf("UC %lu e atendida pela equipe '%s'.\n", uc, in->ativo->equipe);
}

/* Em cada fila de urgencia todos os chamados exigem o mesmo tipo de equipe
 * (urgencia 1 = fio caido = linha viva; 2 e 3 = rede), entao olhar a cabeca
 * da fila basta. Se a equipe do chamado mais urgente nao existe, a central
 * segue para o proximo chamado que possa ser atendido. */
void despachar(Sistema *s) {
    int primeiro = 1, bloqueou = 0;
    for (int q = 0; q < 3; q++) {
        Chamado *c = s->central.ini[q];
        if (!c) continue;
        Equipe *e = eq_desenfileirar(&s->eqs, equipe_necessaria(c->tipo));
        if (e) {
            central_remover(&s->central, c);
            c->status = CH_EM_ATENDIMENTO;
            snprintf(c->equipe, TAM_NOME, "%s", e->nome);
            e->status = EQ_EM_ATENDIMENTO;
            e->chamado = c;
            if (bloqueou)
                puts("Aviso: o chamado mais urgente aguarda equipe do tipo adequado.");
            printf("Despachado: '%s' (%s) -> UC %lu (%s, urgencia %d).\n",
                   e->nome, nome_tipo_equipe(e->tipo), c->uc, nome_tipo_chamado(c->tipo), c->urgencia);
            return;
        }
        if (primeiro) bloqueou = 1;
        primeiro = 0;
    }
    if (s->central.n == 0) puts("Nenhum chamado pendente.");
    else puts("Sem equipe adequada disponivel no momento; chamados continuam na central.");
}

/* ================= Modulo 4 ================= */
void encerrar(Sistema *s, const char *nome_equipe) {
    Equipe *e = eq_buscar(&s->eqs, nome_equipe);
    if (!e) { printf("Erro: equipe '%s' nao encontrada.\n", nome_equipe); return; }
    if (e->status != EQ_EM_ATENDIMENTO) {
        printf("Erro: equipe '%s' nao esta em atendimento.\n", nome_equipe);
        return;
    }
    Chamado *c = e->chamado;
    c->status = CH_CONCLUIDO;
    e->chamado = NULL;
    e->status = EQ_DISPONIVEL;
    eq_enfileirar(&s->eqs, e);               /* vai para o fim: livre ha menos tempo */
    Instalacao *in = reg_buscar(s->reg, c->uc);
    if (in) {
        in->ativo = NULL;
        reg_definir_status(s->reg, in, ST_COM_ENERGIA);
    }
    hist_inserir(&s->hist, c);
    printf("Atendimento da UC %lu encerrado; equipe '%s' disponivel.\n", c->uc, e->nome);
}

static void consulta_hist(Sistema *s, const char *titulo,
                          int (*pred)(const Chamado *, const void *), const void *arg) {
    size_t n = 0;
    printf("%s\n", titulo);
    for (Chamado *p = s->hist.ini; p; p = p->prox)
        if (pred(p, arg)) { printf("  "); chamado_imprimir(p); n++; }
    if (!n) puts("  (nenhum)");
}
static int pred_equipe(const Chamado *c, const void *a) { return strcmp(c->equipe, (const char *)a) == 0; }
static int pred_uc(const Chamado *c, const void *a) { return c->uc == *(const unsigned long *)a; }
static int pred_cancel(const Chamado *c, const void *a) { (void)a; return c->status == CH_CANCELADO; }
static int pred_tipo(const Chamado *c, const void *a) { return c->tipo == *(const TipoChamado *)a; }

void consulta_por_equipe(Sistema *s, const char *nome) {
    consulta_hist(s, "Chamados atendidos pela equipe:", pred_equipe, nome);
}
void consulta_por_instalacao(Sistema *s, unsigned long uc) {
    consulta_hist(s, "Chamados da instalacao (historico):", pred_uc, &uc);
}
void consulta_cancelados(Sistema *s) { consulta_hist(s, "Chamados cancelados:", pred_cancel, NULL); }
void consulta_por_tipo(Sistema *s, TipoChamado t) {
    consulta_hist(s, "Chamados do tipo (historico):", pred_tipo, &t);
}
