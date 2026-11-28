#ifndef COMANDO_H
#define COMANDO_H

#include "pessoa.h"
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

typedef struct comando {
    TipoOperacao op;
    EntidadeAlvo entidade;
    char sql_original[MAX_SQL];
    int order_by_nome;
    int codigo;
    int codigo_pes;
    int codigo_tipo_pet;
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

typedef struct no_comando {
    Comando info;
    struct no_comando *prox;
} NoComando;

typedef struct fila_comando {
    NoComando *inicio;
    NoComando *fim;
    int quantidade;
} FilaComando;

FilaComando *criar_fila(void);
int fila_vazia(const FilaComando *fila);
int enfileirar(FilaComando *fila, Comando comando);
int desenfileirar(FilaComando *fila, Comando *comando_saida);
void liberar_fila(FilaComando *fila);

int parse_comando_sql(const char *linha_sql, Comando *comando_saida);
int ler_script_arquivo(const char *caminho, FilaComando *fila_geral);
void triar_fila_geral(
    FilaComando *geral,
    FilaComando *fila_pessoa,
    FilaComando *fila_tipo_pet,
    FilaComando *fila_pet
);
void executar_fila_especifica(
    FilaComando *fila,
    NoPessoa **pessoas,
    NoTipoPet **tipos_pet,
    NoPet **pets
);

#endif
