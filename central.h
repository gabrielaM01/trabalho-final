#ifndef CENTRAL_H
#define CENTRAL_H
#include "instalacao.h"
#include "chamado.h"
#include "equipe.h"

typedef struct {
    Registro *reg;       /* Modulo 1 */
    Central central;     /* Modulo 2 */
    Equipes eqs;         /* Modulo 3 */
    Historico hist;      /* Modulo 4 */
} Sistema;

Sistema *sistema_criar(void);
void sistema_destruir(Sistema *s);

/* Modulo 1 */
void inst_cadastrar(Sistema *s, unsigned long uc, const char *nome, TipoInst t);
void inst_atualizar(Sistema *s, unsigned long uc, const char *nome, TipoInst t);
void inst_remover(Sistema *s, unsigned long uc);
void inst_consultar(Sistema *s, unsigned long uc);
void inst_listar_sem_energia(Sistema *s);
void inst_contar_sem_energia(Sistema *s);
void inst_listar_tipo(Sistema *s, TipoInst t);

/* Modulo 2 */
void chamado_abrir(Sistema *s, unsigned long uc, TipoChamado t);
void chamado_cancelar(Sistema *s, unsigned long uc);
void chamado_proximo(Sistema *s);
void chamado_pendentes(Sistema *s);

/* Modulo 3 */
void equipe_cadastrar(Sistema *s, const char *nome, TipoEquipe t);
void equipe_consultar(Sistema *s, const char *nome);
void equipe_da_instalacao(Sistema *s, unsigned long uc);
void despachar(Sistema *s);

/* Modulo 4 */
void encerrar(Sistema *s, const char *nome_equipe);
void consulta_por_equipe(Sistema *s, const char *nome);
void consulta_por_instalacao(Sistema *s, unsigned long uc);
void consulta_cancelados(Sistema *s);
void consulta_por_tipo(Sistema *s, TipoChamado t);

#endif
