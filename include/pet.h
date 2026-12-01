#ifndef PET_H
#define PET_H

#include "pessoa.h"
#include "tipo_pet.h"
#include "hash.h"
#include "persistencia.h"

/* Registro do pet; os códigos de pessoa e tipo são referências obrigatórias. */
typedef struct pet {
    int codigo;
    int codigo_pes;
    char nome[MAX_STRING];
    int codigo_tipo_pet;
} Pet;

/* Nó da lista duplamente encadeada de pets. */
typedef struct no_pet {
    Pet registro;
    struct no_pet *ant;
    struct no_pet *prox;
} NoPet;

/* Cadastro, busca, alteração e remoção de pets. */
NoPet *criar_lista_pet(void);
NoPet *buscar_pet_por_codigo(
    NoPet *cabeca, const IndicesHash *indices, int codigo
);
/* A inserção valida unicidade do código e existência de dono/tipo. */
int inserir_pet(
    NoPet **cabeca_pets,
    IndicesHash *indices,
    Pet pet
);
/* A atualização valida cada nova referência antes de alterar o registro. */
int atualizar_pet(
    NoPet *cabeca_pets,
    const IndicesHash *indices,
    Pet pet,
    int alterar_nome,
    int alterar_codigo_pes,
    int alterar_codigo_tipo
);
int remover_pet(NoPet **cabeca, IndicesHash *indices, int codigo);
int possui_pets_associados(NoPet *cabeca_pets, int codigo_pes);
void exibir_pets(NoPet *cabeca);
void exibir_pet_por_codigo(
    NoPet *cabeca, const IndicesHash *indices, int codigo
);
void liberar_lista_pet(NoPet **cabeca);
int importar_pets_texto(
    NoPet **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
);
ResultadoCargaBinaria carregar_pets_binario(
    NoPet **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
);
int salvar_pets_binario(NoPet *cabeca, const char *caminho_arquivo);
void processar_select_pet_order_by_nome(
    NoPet *cabeca, int filtrar_por_codigo, int codigo
);

#endif
