#ifndef COMANDO_H
#define COMANDO_H

#include "pet.h"

#define MAX_SQL 512

typedef enum {
    OP_INVALIDA = 0,
    OP_INSERT,
    OP_UPDATE,
    OP_DELETE,
    OP_SELECT
} TipoOperacao;

typedef enum {
    ENT_DESCONHECIDA = 0,
    ENT_PESSOA,
    ENT_TIPO_PET,
    ENT_PET
} EntidadeAlvo;

typedef enum {
    ORDENACAO_NENHUMA = 0,
    ORDENACAO_NOME,
    ORDENACAO_DESCRICAO
} CampoOrdenacao;

typedef struct comando {
    TipoOperacao op;
    EntidadeAlvo entidade;
    char sql_original[MAX_SQL];
    CampoOrdenacao ordenacao;
    unsigned long ordem_script;
    int codigo;
    int codigo_pes;
    int codigo_tipo_pet;
    int tem_filtro_codigo;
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
