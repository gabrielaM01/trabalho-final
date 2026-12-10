#ifndef EQUIPE_H
#define EQUIPE_H
#include <stddef.h>
#include "tipos.h"

/* Modulo 3: arvore binaria de busca (cadastro por nome, listagem ordenada)
 * + uma fila FIFO de disponiveis por tipo (quem esta livre ha mais tempo sai primeiro). */
typedef struct {
    Equipe *raiz;
    Equipe *disp_ini[2], *disp_fim[2];
    size_t n;
} Equipes;

void eq_iniciar(Equipes *s);
int eq_cadastrar(Equipes *s, Equipe *e);            /* 0 se o nome ja existe */
Equipe *eq_buscar(const Equipes *s, const char *nome);
void eq_enfileirar(Equipes *s, Equipe *e);          /* equipe fica disponivel */
Equipe *eq_desenfileirar(Equipes *s, TipoEquipe t); /* a disponivel ha mais tempo */
void eq_listar(const Equipes *s, int filtro_status);/* -1 = todas */
void eq_destruir(Equipes *s);                       /* libera equipes e chamados em atendimento */

#endif
