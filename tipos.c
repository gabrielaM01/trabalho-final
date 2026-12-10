#include <ctype.h>
#include "tipos.h"

int str_igual(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}

const char *nome_tipo_inst(TipoInst t) {
    static const char *n[] = {"Residencial", "Comercial", "Industrial", "Servico essencial"};
    return n[t];
}
const char *nome_status_inst(StatusInst s) { return s == ST_SEM_ENERGIA ? "Sem energia" : "Com energia"; }
const char *nome_tipo_equipe(TipoEquipe t) { return t == EQ_LINHA_VIVA ? "Linha viva" : "Rede"; }
const char *nome_status_equipe(StatusEquipe s) { return s == EQ_DISPONIVEL ? "Disponivel" : "Em atendimento"; }
const char *nome_tipo_chamado(TipoChamado t) {
    static const char *n[] = {"Fio caido", "Poste danificado", "Transformador com defeito", "Falta de energia"};
    return n[t];
}
const char *nome_status_chamado(StatusChamado s) {
    static const char *n[] = {"Aberto", "Em atendimento", "Concluido", "Cancelado"};
    return n[s];
}
const char *nome_urgencia(int u) {
    static const char *n[] = {"Risco a vida", "Servico essencial", "Demais casos"};
    return n[u - 1];
}

int parse_tipo_inst(const char *s) {
    if (str_igual(s, "residencial")) return INST_RESIDENCIAL;
    if (str_igual(s, "comercial")) return INST_COMERCIAL;
    if (str_igual(s, "industrial")) return INST_INDUSTRIAL;
    if (str_igual(s, "essencial")) return INST_ESSENCIAL;
    return -1;
}
int parse_tipo_equipe(const char *s) {
    if (str_igual(s, "linhaviva")) return EQ_LINHA_VIVA;
    if (str_igual(s, "rede")) return EQ_REDE;
    return -1;
}
int parse_tipo_chamado(const char *s) {
    if (str_igual(s, "fio")) return CH_FIO_CAIDO;
    if (str_igual(s, "poste")) return CH_POSTE;
    if (str_igual(s, "transformador")) return CH_TRANSFORMADOR;
    if (str_igual(s, "falta")) return CH_FALTA_ENERGIA;
    return -1;
}

/* Fio caido e situacao de risco: exige equipe de linha viva. Demais: rede. */
TipoEquipe equipe_necessaria(TipoChamado t) {
    return t == CH_FIO_CAIDO ? EQ_LINHA_VIVA : EQ_REDE;
}
