#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipe.h"
#include "chamado.h"

void eq_iniciar(Equipes *s) { memset(s, 0, sizeof *s); }

void eq_enfileirar(Equipes *s, Equipe *e) {
    int t = e->tipo;
    e->prox = NULL;
    if (s->disp_fim[t]) s->disp_fim[t]->prox = e; else s->disp_ini[t] = e;
    s->disp_fim[t] = e;
}

Equipe *eq_desenfileirar(Equipes *s, TipoEquipe t) {
    Equipe *e = s->disp_ini[t];
    if (!e) return NULL;
    s->disp_ini[t] = e->prox;
    if (!s->disp_ini[t]) s->disp_fim[t] = NULL;
    e->prox = NULL;
    return e;
}

int eq_cadastrar(Equipes *s, Equipe *e) {
    Equipe **pp = &s->raiz;
    while (*pp) {
        int c = strcmp(e->nome, (*pp)->nome);
        if (c == 0) return 0;
        pp = c < 0 ? &(*pp)->esq : &(*pp)->dir;
    }
    e->esq = e->dir = NULL;
    *pp = e;
    s->n++;
    eq_enfileirar(s, e);
    return 1;
}

Equipe *eq_buscar(const Equipes *s, const char *nome) {
    Equipe *p = s->raiz;
    while (p) {
        int c = strcmp(nome, p->nome);
        if (c == 0) return p;
        p = c < 0 ? p->esq : p->dir;
    }
    return NULL;
}

static void imprimir_equipe(const Equipe *e) {
    printf("  %s | %s | %s", e->nome, nome_tipo_equipe(e->tipo), nome_status_equipe(e->status));
    if (e->chamado)
        printf(" | atende UC %lu (%s)", e->chamado->uc, nome_tipo_chamado(e->chamado->tipo));
    putchar('\n');
}

static void listar_rec(const Equipe *r, int filtro, int *cont) {
    if (!r) return;
    listar_rec(r->esq, filtro, cont);
    if (filtro < 0 || (int)r->status == filtro) { imprimir_equipe(r); (*cont)++; }
    listar_rec(r->dir, filtro, cont);
}

void eq_listar(const Equipes *s, int filtro_status) {
    int cont = 0;
    listar_rec(s->raiz, filtro_status, &cont);
    if (cont == 0) puts("  (nenhuma equipe)");
}

static void destruir_rec(Equipe *r) {
    if (!r) return;
    destruir_rec(r->esq);
    destruir_rec(r->dir);
    free(r->chamado);      /* chamado em atendimento so e referenciado pela equipe */
    free(r);
}

void eq_destruir(Equipes *s) {
    destruir_rec(s->raiz);
    eq_iniciar(s);
}
