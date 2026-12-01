#include <stdlib.h>
#include <string.h>

#include "hash.h"

static size_t indice_hash(int codigo, size_t capacidade) {
    return (size_t)(unsigned int)codigo % capacidade;
}

int hash_inicializar(TabelaHash *tabela, size_t capacidade) {
    if (tabela == NULL) {
        return 0;
    }

    if (capacidade < 17) {
        capacidade = 17;
    }

    tabela->baldes = calloc(capacidade, sizeof(*tabela->baldes));
    if (tabela->baldes == NULL) {
        tabela->capacidade = 0;
        tabela->quantidade = 0;
        return 0;
    }

    tabela->capacidade = capacidade;
    tabela->quantidade = 0;
    return 1;
}

void *hash_buscar(const TabelaHash *tabela, int codigo) {
    if (tabela == NULL || tabela->baldes == NULL || tabela->capacidade == 0) {
        return NULL;
    }

    size_t indice = indice_hash(codigo, tabela->capacidade);
    for (EntradaHash *entrada = tabela->baldes[indice];
         entrada != NULL;
         entrada = entrada->prox) {
        if (entrada->codigo == codigo) {
            return entrada->valor;
        }
    }
    return NULL;
}

int hash_inserir(TabelaHash *tabela, int codigo, void *valor) {
    if (tabela == NULL || tabela->baldes == NULL || valor == NULL ||
        hash_buscar(tabela, codigo) != NULL) {
        return 0;
    }

    size_t indice = indice_hash(codigo, tabela->capacidade);
    EntradaHash *nova_entrada = malloc(sizeof(*nova_entrada));
    if (nova_entrada == NULL) {
        return 0;
    }

    nova_entrada->codigo = codigo;
    nova_entrada->valor = valor;
    nova_entrada->prox = tabela->baldes[indice];
    tabela->baldes[indice] = nova_entrada;
    tabela->quantidade++;
    return 1;
}

int hash_remover(TabelaHash *tabela, int codigo) {
    if (tabela == NULL || tabela->baldes == NULL || tabela->capacidade == 0) {
        return 0;
    }

    size_t indice = indice_hash(codigo, tabela->capacidade);
    EntradaHash *atual = tabela->baldes[indice];
    EntradaHash *anterior = NULL;

    while (atual != NULL && atual->codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        tabela->baldes[indice] = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
    tabela->quantidade--;
    return 1;
}

void hash_destruir(TabelaHash *tabela) {
    if (tabela == NULL || tabela->baldes == NULL) {
        return;
    }

    for (size_t i = 0; i < tabela->capacidade; i++) {
        EntradaHash *atual = tabela->baldes[i];
        while (atual != NULL) {
            EntradaHash *removida = atual;
            atual = atual->prox;
            free(removida);
        }
    }

    free(tabela->baldes);
    tabela->baldes = NULL;
    tabela->capacidade = 0;
    tabela->quantidade = 0;
}

int indices_hash_inicializar(IndicesHash *indices, size_t capacidade) {
    if (indices == NULL) {
        return 0;
    }

    memset(indices, 0, sizeof(*indices));
    if (!hash_inicializar(&indices->pessoas, capacidade) ||
        !hash_inicializar(&indices->tipos_pet, capacidade) ||
        !hash_inicializar(&indices->pets, capacidade)) {
        indices_hash_destruir(indices);
        return 0;
    }
    return 1;
}

void indices_hash_destruir(IndicesHash *indices) {
    if (indices == NULL) {
        return;
    }
    hash_destruir(&indices->pessoas);
    hash_destruir(&indices->tipos_pet);
    hash_destruir(&indices->pets);
}
