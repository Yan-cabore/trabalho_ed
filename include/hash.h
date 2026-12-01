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

/* Um índice por entidade; cada valor aponta para um nó da lista correspondente. */
typedef struct indices_hash {
    TabelaHash pessoas;
    TabelaHash tipos_pet;
    TabelaHash pets;
} IndicesHash;

/* Inicializa uma tabela com encadeamento separado para colisões. */
int hash_inicializar(TabelaHash *tabela, size_t capacidade);

/* Retorna o valor associado ao código ou NULL se a chave não existir. */
void *hash_buscar(const TabelaHash *tabela, int codigo);

/* Adiciona codigo -> valor; recusa chaves repetidas. */
int hash_inserir(TabelaHash *tabela, int codigo, void *valor);

/* Remove a chave, sem liberar o valor apontado. */
int hash_remover(TabelaHash *tabela, int codigo);

/* Libera os nós da tabela, mas não os registros das listas. */
void hash_destruir(TabelaHash *tabela);

int indices_hash_inicializar(IndicesHash *indices, size_t capacidade);
void indices_hash_destruir(IndicesHash *indices);

#endif
