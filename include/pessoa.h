#ifndef PESSOA_H
#define PESSOA_H

#include "hash.h"
#include "persistencia.h"

#define MAX_STRING 100
#define MAX_DATE 11

struct no_pet;

/* Registro de pessoa; fone/endereco são opcionais, nome/data são obrigatórios. */
typedef struct pessoa {
    int codigo;
    char nome[MAX_STRING];
    char fone[MAX_STRING];
    char data_nascimento[MAX_DATE];
    char endereco[MAX_STRING];
} Pessoa;

/* Nó com ligações para os vizinhos anterior e próximo. */
typedef struct no_pessoa {
    Pessoa registro;
    struct no_pessoa *ant;
    struct no_pessoa *prox;
} NoPessoa;

/* Cria uma lista vazia (cabeça NULL). */
NoPessoa* criar_lista_pessoa(void);

/* Recebe &cabeca porque inserir/remover pode alterar a cabeça da lista. */
int inserir_pessoa(NoPessoa **cabeca, IndicesHash *indices, Pessoa pessoa);

NoPessoa* buscar_pessoa_por_codigo(
    NoPessoa *cabeca, const IndicesHash *indices, int codigo
);

int atualizar_pessoa(
    NoPessoa *cabeca,
    const IndicesHash *indices,
    Pessoa pessoa,
    int alterar_nome,
    int alterar_fone,
    int alterar_data,
    int alterar_endereco
);

/* Não remove uma pessoa enquanto houver pets associados a ela. */
int remover_pessoa(
    NoPessoa **cabeca,
    IndicesHash *indices,
    int codigo,
    struct no_pet *cabeca_pets
);

/* Confere formato dd/mm/aaaa, calendário válido e ano entre 1900 e 2099. */
int validar_data_nascimento(const char *data);

void exibir_pessoas(NoPessoa *cabeca);
void exibir_pessoa_por_codigo(
    NoPessoa *cabeca, const IndicesHash *indices, int codigo
);

void liberar_lista_pessoa(NoPessoa **cabeca);

int importar_pessoas_texto(
    NoPessoa **cabeca, IndicesHash *indices, const char *caminho_arquivo
);

ResultadoCargaBinaria carregar_pessoas_binario(
    NoPessoa **cabeca, IndicesHash *indices, const char *caminho_arquivo
);
int salvar_pessoas_binario(NoPessoa *cabeca, const char *caminho_arquivo);

/* SELECT ordenado pode receber filtro por código; a BST é temporária. */
void processar_select_pessoa_order_by_nome(
    NoPessoa *cabeca_pessoas, int filtrar_por_codigo, int codigo
);

#endif
