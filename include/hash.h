#ifndef HASH_H
#define HASH_H

#include <stddef.h>

typedef struct entrada_hash {
    int codigo;
    void *valor;
    struct entrada_hash *prox;
} EntradaHash;

typedef struct tabela_hash {
    size_t capacidade;
    size_t quantidade;
    EntradaHash **baldes;
} TabelaHash;

typedef struct indices_hash {
    TabelaHash pessoas;
    TabelaHash tipos_pet;
    TabelaHash pets;
} IndicesHash;

int hash_inicializar(TabelaHash *tabela, size_t capacidade);

void *hash_buscar(const TabelaHash *tabela, int codigo);

int hash_inserir(TabelaHash *tabela, int codigo, void *valor);

int hash_remover(TabelaHash *tabela, int codigo);

void hash_destruir(TabelaHash *tabela);

int indices_hash_inicializar(IndicesHash *indices, size_t capacidade);
void indices_hash_destruir(IndicesHash *indices);

#endif
