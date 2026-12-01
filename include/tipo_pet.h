#ifndef TIPO_PET_H
#define TIPO_PET_H

#include "hash.h"
#include "persistencia.h"
#include "pessoa.h"

/* Tipo de pet: código único e descrição obrigatória. */
typedef struct tipo_pet {
    int codigo;
    char descricao[MAX_STRING];
} TipoPet;

/* Nó da lista duplamente encadeada de tipos. */
typedef struct no_tipo_pet {
    TipoPet registro;
    struct no_tipo_pet *ant;
    struct no_tipo_pet *prox;
} NoTipoPet;

/* Cadastro, busca, alteração e remoção de tipos. */
NoTipoPet *criar_lista_tipo_pet(void);
NoTipoPet *buscar_tipo_pet_por_codigo(
    NoTipoPet *cabeca, const IndicesHash *indices, int codigo
);
int inserir_tipo_pet(NoTipoPet **cabeca, IndicesHash *indices, TipoPet tipo);
int atualizar_tipo_pet(
    NoTipoPet *cabeca, const IndicesHash *indices, TipoPet tipo
);
/* Impede remover um tipo que ainda esteja associado a algum pet. */
int remover_tipo_pet(
    NoTipoPet **cabeca,
    IndicesHash *indices,
    int codigo,
    struct no_pet *pets
);
void exibir_tipos_pet(NoTipoPet *cabeca);
void exibir_tipo_pet_por_codigo(
    NoTipoPet *cabeca, const IndicesHash *indices, int codigo
);
void liberar_lista_tipo_pet(NoTipoPet **cabeca);
/* Persistência textual dos registros, sem gravar ponteiros da lista. */
int importar_tipos_pet_texto(
    NoTipoPet **cabeca, IndicesHash *indices, const char *caminho_arquivo
);
ResultadoCargaBinaria carregar_tipos_pet_binario(
    NoTipoPet **cabeca, IndicesHash *indices, const char *caminho_arquivo
);
int salvar_tipos_pet_binario(NoTipoPet *cabeca, const char *caminho_arquivo);
void processar_select_tipo_pet_order_by_descricao(
    NoTipoPet *cabeca, int filtrar_por_codigo, int codigo
);

#endif
