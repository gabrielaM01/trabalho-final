#ifndef INSTALACAO_H
#define INSTALACAO_H
#include <stddef.h>
#include "tipos.h"

/* Modulo 1: tabela hash com encadeamento, redimensionada (relinkando os nos). */
typedef struct {
    Instalacao **bk;
    size_t cap, n, sem_energia;
} Registro;

Registro *reg_criar(void);
void reg_destruir(Registro *r);                       /* libera as instalacoes */
int reg_inserir(Registro *r, Instalacao *in);         /* 0 se a UC ja existe */
Instalacao *reg_buscar(Registro *r, unsigned long uc);
Instalacao *reg_remover(Registro *r, unsigned long uc);  /* devolve o no desligado */
void reg_definir_status(Registro *r, Instalacao *in, StatusInst st);
void reg_percorrer(Registro *r, void (*f)(Instalacao *, void *), void *ctx);

#endif
