#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chamado.h"

void chamado_imprimir(const Chamado *c) {
    printf("UC %lu | %s | urgencia %d (%s) | %s | equipe: %s\n",
           c->uc, nome_tipo_chamado(c->tipo), c->urgencia, nome_urgencia(c->urgencia),
           nome_status_chamado(c->status), c->equipe[0] ? c->equipe : "-");
}

/* ---------- Central ---------- */
void central_iniciar(Central *c) { memset(c, 0, sizeof *c); }

void central_inserir(Central *c, Chamado *ch) {
    int q = ch->urgencia - 1;
    ch->prox = NULL;
    ch->ant = c->fim[q];
    if (c->fim[q]) c->fim[q]->prox = ch; else c->ini[q] = ch;
    c->fim[q] = ch;
    c->n++;
}

void central_remover(Central *c, Chamado *ch) {
    int q = ch->urgencia - 1;
    if (ch->ant) ch->ant->prox = ch->prox; else c->ini[q] = ch->prox;
    if (ch->prox) ch->prox->ant = ch->ant; else c->fim[q] = ch->ant;
    ch->prox = ch->ant = NULL;
    c->n--;
}

Chamado *central_proximo(const Central *c) {
    for (int q = 0; q < 3; q++) if (c->ini[q]) return c->ini[q];
    return NULL;
}

void central_listar(const Central *c) {
    if (c->n == 0) { puts("Nenhum chamado pendente."); return; }
    printf("%zu chamado(s) pendente(s), em ordem de atendimento:\n", c->n);
    for (int q = 0; q < 3; q++)
        for (Chamado *p = c->ini[q]; p; p = p->prox) { printf("  "); chamado_imprimir(p); }
}

void central_destruir(Central *c) {
    for (int q = 0; q < 3; q++) {
        Chamado *p = c->ini[q];
        while (p) { Chamado *prox = p->prox; free(p); p = prox; }
        c->ini[q] = c->fim[q] = NULL;
    }
    c->n = 0;
}

/* ---------- Historico ---------- */
void hist_iniciar(Historico *h) { memset(h, 0, sizeof *h); h->pagina = 1; }

void hist_inserir(Historico *h, Chamado *ch) {
    ch->prox = NULL;
    ch->ant = h->fim;
    if (h->fim) h->fim->prox = ch; else { h->ini = ch; h->pagina_ini = ch; }
    h->fim = ch;
    h->n++;
}

void hist_primeira_pagina(Historico *h) { h->pagina_ini = h->ini; h->pagina = 1; }

void hist_mostrar(const Historico *h) {
    if (!h->pagina_ini) { puts("Historico vazio."); return; }
    size_t primeiro = (h->pagina - 1) * TAM_PAGINA + 1, k = 0;
    const Chamado *p = h->pagina_ini;
    while (p && k < TAM_PAGINA) { k++; p = p->prox; }
    printf("--- Historico, pagina %zu (chamados %zu a %zu de %zu) ---\n",
           h->pagina, primeiro, primeiro + k - 1, h->n);
    p = h->pagina_ini;
    for (size_t i = 0; i < k; i++, p = p->prox) { printf("  "); chamado_imprimir(p); }
}

void hist_avancar(Historico *h) {
    if (!h->pagina_ini) { puts("Historico vazio."); return; }
    Chamado *p = h->pagina_ini;
    for (int i = 0; i < TAM_PAGINA && p; i++) p = p->prox;
    if (!p) { puts("Ja esta na ultima pagina."); return; }
    h->pagina_ini = p;
    h->pagina++;
    hist_mostrar(h);
}

void hist_voltar(Historico *h) {
    if (!h->pagina_ini || !h->pagina_ini->ant) { puts("Ja esta na primeira pagina."); return; }
    Chamado *p = h->pagina_ini;
    for (int i = 0; i < TAM_PAGINA; i++) p = p->ant;   /* paginas comecam em multiplos de 5 */
    h->pagina_ini = p;
    h->pagina--;
    hist_mostrar(h);
}

void hist_destruir(Historico *h) {
    Chamado *p = h->ini;
    while (p) { Chamado *prox = p->prox; free(p); p = prox; }
    h->ini = h->fim = h->pagina_ini = NULL;
    h->n = 0;
}
