#ifndef COMANDO_H
#define COMANDO_H

#include "pessoa.h"
#include "pet.h"

// Tipos de Operação SQL-like
typedef enum {
    OP_INVALIDA = 0,
    OP_INSERT,
    OP_UPDATE,
    OP_DELETE,
    OP_SELECT
} TipoOperacao;

// Entidades Alvo
typedef enum {
    ENT_DESCONHECIDA = 0,
    ENT_PESSOA,
    ENT_TIPO_PET,
    ENT_PET
} EntidadeAlvo;

// -------------------------------------------------------------
// Estrutura do Comando Parsed
// -------------------------------------------------------------
typedef struct comando {
    TipoOperacao op;
    EntidadeAlvo entidade;
    char sql_original;
    int order_by_nome; // Flag 1 se contiver "ORDER BY nome", 0 caso contrário

    // Campos extraídos do parser (preenchidos conforme a operação)
    int codigo;
    int codigo_pes;
    int codigo_tipo_pet;
    char nome[MAX_STRING];
    char fone[MAX_STRING];
    char data_nascimento[MAX_DATE];
    char endereco[MAX_STRING];
    char descricao[MAX_STRING];
} Comando;

// -------------------------------------------------------------
// Nó e Estrutura da Fila (Simplesmente Encadeada - FIFO)
// -------------------------------------------------------------
typedef struct no_comando {
    Comando info;
    struct no_comando *prox;
} NoComando;

typedef struct {
    NoComando *inicio;
    NoComando *fim;
    int quantidade;
} FilaComando;

// -------------------------------------------------------------
// Protótipos das Funções de Fila
// -------------------------------------------------------------
FilaComando* criar_fila(void);
int enfileirar(FilaComando *f, Comando cmd);
int desenfileirar(FilaComando *f, Comando *cmd_out);
int fila_vazia(FilaComando *f);
void liberar_fila(FilaComando *f);

// -------------------------------------------------------------
// Protótipos de Parser e Processamento de Scripts
// -------------------------------------------------------------
int parse_comando_sql(const char *linha_sql, Comando *cmd_out);
int ler_script_arquivo(const char *filepath, FilaComando *fila_geral);
void triar_fila_geral(FilaComando *geral, FilaComando *f_pessoa, FilaComando *f_tipo_pet, FilaComando *f_pet);

// -------------------------------------------------------------
// Protótipo de Execução das Filas Específicas
// -------------------------------------------------------------
void executar_fila_especifica(FilaComando *f_especifica, NoPessoa **head_pessoa, NoTipoPet **head_tipo, NoPet **head_pet);

#endif