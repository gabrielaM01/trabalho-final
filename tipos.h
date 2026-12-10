#ifndef TIPOS_H
#define TIPOS_H

#define TAM_NOME 64

typedef enum { INST_RESIDENCIAL, INST_COMERCIAL, INST_INDUSTRIAL, INST_ESSENCIAL } TipoInst;
typedef enum { ST_COM_ENERGIA, ST_SEM_ENERGIA } StatusInst;
typedef enum { EQ_LINHA_VIVA, EQ_REDE } TipoEquipe;
typedef enum { EQ_DISPONIVEL, EQ_EM_ATENDIMENTO } StatusEquipe;
typedef enum { CH_FIO_CAIDO, CH_POSTE, CH_TRANSFORMADOR, CH_FALTA_ENERGIA } TipoChamado;
typedef enum { CH_ABERTO, CH_EM_ATENDIMENTO, CH_CONCLUIDO, CH_CANCELADO } StatusChamado;

struct Chamado;

/* Cada entidade e alocada uma unica vez; os ponteiros de ligacao ficam
 * dentro do proprio no (listas intrusivas), entao mover = trocar ponteiros. */
typedef struct Instalacao {
    unsigned long uc;
    char titular[TAM_NOME];
    TipoInst tipo;
    StatusInst status;
    struct Chamado *ativo;          /* chamado em andamento (Aberto/Em atendimento) ou NULL */
    struct Instalacao *prox;        /* encadeamento da tabela hash */
} Instalacao;

typedef struct Chamado {
    unsigned long uc;
    TipoChamado tipo;
    int urgencia;                   /* 1, 2 ou 3 */
    char equipe[TAM_NOME];          /* vazio ate o despacho */
    StatusChamado status;
    struct Chamado *prox, *ant;     /* fila da central OU historico */
} Chamado;

typedef struct Equipe {
    char nome[TAM_NOME];
    TipoEquipe tipo;
    StatusEquipe status;
    Chamado *chamado;               /* NULL quando disponivel */
    struct Equipe *esq, *dir;       /* arvore de busca (cadastro por nome) */
    struct Equipe *prox;            /* fila de equipes disponiveis */
} Equipe;

int str_igual(const char *a, const char *b);   /* comparacao sem diferenciar maiusculas */
const char *nome_tipo_inst(TipoInst t);
const char *nome_status_inst(StatusInst s);
const char *nome_tipo_equipe(TipoEquipe t);
const char *nome_status_equipe(StatusEquipe s);
const char *nome_tipo_chamado(TipoChamado t);
const char *nome_status_chamado(StatusChamado s);
const char *nome_urgencia(int u);
int parse_tipo_inst(const char *s);     /* residencial|comercial|industrial|essencial */
int parse_tipo_equipe(const char *s);   /* linhaviva|rede */
int parse_tipo_chamado(const char *s);  /* fio|poste|transformador|falta */
TipoEquipe equipe_necessaria(TipoChamado t);

#endif
