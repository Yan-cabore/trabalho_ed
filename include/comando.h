#ifndef COMANDO_H
#define COMANDO_H

#include "pet.h"

/* Limite do texto SQL-like original guardado em cada comando. */
#define MAX_SQL 512

/* O que fazer com a entidade: inserir, alterar, remover ou consultar. */
typedef enum {
    OP_INVALIDA = 0,
    OP_INSERT,
    OP_UPDATE,
    OP_DELETE,
    OP_SELECT
} TipoOperacao;

/* Em qual lista a operação será executada. */
typedef enum {
    ENT_DESCONHECIDA = 0,
    ENT_PESSOA,
    ENT_TIPO_PET,
    ENT_PET
} EntidadeAlvo;

/* Campo usado para ordenar uma consulta; NONE significa sem ORDER BY. */
typedef enum {
    ORDENACAO_NENHUMA = 0,
    ORDENACAO_NOME,
    ORDENACAO_DESCRICAO
} CampoOrdenacao;

/*
 * Comando é a representação estruturada de uma linha SQL-like.
 * Os campos has_* distinguem valor omitido de valor numérico/textual zero.
 */
typedef struct comando {
    TipoOperacao op;
    EntidadeAlvo entidade;
    char sql_original[MAX_SQL];
    CampoOrdenacao ordenacao;
    unsigned long ordem_script; /* Posição original no script, usada após a triagem. */
    int codigo;
    int codigo_pes;
    int codigo_tipo_pet;
    int tem_filtro_codigo; /* Indica se SELECT tem WHERE codigo = ... */
    int codigo_filtro;
    int has_nome;
    int has_fone;
    int has_data_nascimento;
    int has_endereco;
    int has_descricao;
    int has_codigo_pes;
    int has_codigo_tipo_pet;
    char nome[MAX_STRING];
    char fone[MAX_STRING];
    char data_nascimento[MAX_DATE];
    char endereco[MAX_STRING];
    char descricao[MAX_STRING];
} Comando;

#endif
