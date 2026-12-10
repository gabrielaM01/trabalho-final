#ifndef CHAMADO_H
#define CHAMADO_H
#include <stddef.h>
#include "tipos.h"

#define TAM_PAGINA 5

/* Modulo 2: fila de prioridade = 3 filas FIFO duplamente encadeadas
 * (uma por urgencia). Cancelar um chamado e O(1). */
typedef struct {
    Chamado *ini[3], *fim[3];
    size_t n;
} Central;

/* Modulo 4: historico = lista duplamente encadeada (ordem de encerramento),
 * com cursor de pagina para avancar e voltar. */
typedef struct {
    Chamado *ini, *fim;
    Chamado *pagina_ini;
    size_t n, pagina;
} Historico;

void chamado_imprimir(const Chamado *c);

void central_iniciar(Central *c);
void central_inserir(Central *c, Chamado *ch);
void central_remover(Central *c, Chamado *ch);
Chamado *central_proximo(const Central *c);
void central_listar(const Central *c);
void central_destruir(Central *c);

void hist_iniciar(Historico *h);
void hist_inserir(Historico *h, Chamado *ch);
void hist_primeira_pagina(Historico *h);
void hist_mostrar(const Historico *h);
void hist_avancar(Historico *h);
void hist_voltar(Historico *h);
void hist_destruir(Historico *h);

#endif
