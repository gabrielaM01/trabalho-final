#include <stdlib.h>
#include "instalacao.h"

#define CAP_INICIAL 1024   /* potencia de 2 */

static size_t hash_uc(unsigned long uc) {
    unsigned long long x = uc;
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return (size_t)x;
}

Registro *reg_criar(void) {
    Registro *r = calloc(1, sizeof *r);
    if (!r) return NULL;
    r->cap = CAP_INICIAL;
    r->bk = calloc(r->cap, sizeof *r->bk);
    if (!r->bk) { free(r); return NULL; }
    return r;
}

static void reg_redimensionar(Registro *r) {
    size_t ncap = r->cap * 2;
    Instalacao **nb = calloc(ncap, sizeof *nb);
    if (!nb) return;                       /* sem memoria: continua com a tabela atual */
    for (size_t i = 0; i < r->cap; i++) {
        Instalacao *p = r->bk[i];
        while (p) {
            Instalacao *prox = p->prox;
            size_t j = hash_uc(p->uc) & (ncap - 1);
            p->prox = nb[j];
            nb[j] = p;
            p = prox;
        }
    }
    free(r->bk);
    r->bk = nb;
    r->cap = ncap;
}

Instalacao *reg_buscar(Registro *r, unsigned long uc) {
    for (Instalacao *p = r->bk[hash_uc(uc) & (r->cap - 1)]; p; p = p->prox)
        if (p->uc == uc) return p;
    return NULL;
}

int reg_inserir(Registro *r, Instalacao *in) {
    if (reg_buscar(r, in->uc)) return 0;
    if (r->n >= r->cap) reg_redimensionar(r);
    size_t i = hash_uc(in->uc) & (r->cap - 1);
    in->prox = r->bk[i];
    r->bk[i] = in;
    r->n++;
    if (in->status == ST_SEM_ENERGIA) r->sem_energia++;
    return 1;
}

Instalacao *reg_remover(Registro *r, unsigned long uc) {
    Instalacao **pp = &r->bk[hash_uc(uc) & (r->cap - 1)];
    while (*pp) {
        if ((*pp)->uc == uc) {
            Instalacao *x = *pp;
            *pp = x->prox;
            x->prox = NULL;
            r->n--;
            if (x->status == ST_SEM_ENERGIA) r->sem_energia--;
            return x;
        }
        pp = &(*pp)->prox;
    }
    return NULL;
}

void reg_definir_status(Registro *r, Instalacao *in, StatusInst st) {
    if (in->status == st) return;
    if (st == ST_SEM_ENERGIA) r->sem_energia++; else r->sem_energia--;
    in->status = st;
}

void reg_percorrer(Registro *r, void (*f)(Instalacao *, void *), void *ctx) {
    for (size_t i = 0; i < r->cap; i++)
        for (Instalacao *p = r->bk[i]; p; p = p->prox) f(p, ctx);
}

void reg_destruir(Registro *r) {
    if (!r) return;
    for (size_t i = 0; i < r->cap; i++) {
        Instalacao *p = r->bk[i];
        while (p) { Instalacao *prox = p->prox; free(p); p = prox; }
    }
    free(r->bk);
    free(r);
}
