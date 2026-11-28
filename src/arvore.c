#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore.h"

// -------------------------------------------------------------
// Inicialização
// -------------------------------------------------------------

NoArvore* criar_arvore(void) {
    return NULL;
}

// -------------------------------------------------------------
// Inserção na BST (Ordenada por chave/nome via strcmp)
// -------------------------------------------------------------

int a_inserir(NoArvore **raiz, const char *chave, const char *info_formatada) {
    if (raiz == NULL) return 0;

    // Caso base: subárvore vazia, cria novo nó
    if (*raiz == NULL) {
        NoArvore *novo = (NoArvore*) malloc(sizeof(NoArvore));
        if (novo == NULL) {
            printf("Erro: Falha de alocacao de memoria para no da arvore.\n");
            return 0;
        }
        strncpy(novo->chave, chave, MAX_CHAVE - 1);
        novo->chave[MAX_CHAVE - 1] = '\0';

        strncpy(novo->info_formatada, info_formatada, MAX_INFO - 1);
        novo->info_formatada[MAX_INFO - 1] = '\0';

        novo->esq = NULL;
        novo->dir = NULL;
        *raiz = novo;
        return 1;
    }

    // Navegação alfabética na BST
    int comp = strcmp(chave, (*raiz)->chave);
    if (comp < 0) {
        return a_inserir(&((*raiz)->esq), chave, info_formatada);
    } else {
        // Se for maior ou igual, insere na subárvore direita
        return a_inserir(&((*raiz)->dir), chave, info_formatada);
    }
}

// -------------------------------------------------------------
// Percurso Em-Ordem (in-order: Esquerda -> Nó Atual -> Direita)
// Garante a impressão em ordem alfabética
// -------------------------------------------------------------

void a_em_ordem(NoArvore *raiz) {
    if (raiz == NULL) return;

    a_em_ordem(raiz->esq);
    printf("%s\n", raiz->info_formatada);
    a_em_ordem(raiz->dir);
}

// -------------------------------------------------------------
// Desalocação Recursiva da Árvore em Pós-Ordem
// -------------------------------------------------------------

void a_liberar(NoArvore **raiz) {
    if (raiz == NULL || *raiz == NULL) return;

    a_liberar(&((*raiz)->esq));
    a_liberar(&((*raiz)->dir));
    free(*raiz);
    *raiz = NULL;
}

// -------------------------------------------------------------
// Integração: Pessoas (SELECT * FROM pessoa ORDER BY nome)
// -------------------------------------------------------------

void exibir_pessoas_ordenado(NoPessoa *head_pessoa) {
    if (head_pessoa == NULL) {
        printf("Nenhuma pessoa cadastrada para ordenar.\n");
        return;
    }

    NoArvore *raiz = criar_arvore();
    NoPessoa *atual = head_pessoa;
    char buffer[MAX_INFO];

    // 1. Popula a BST com os dados da lista
    while (atual != NULL) {
        snprintf(buffer, sizeof(buffer),
                 "Codigo: %d | Nome: %s | Fone: %s | Nasc: %s | Endereco: %s",
                 atual->info.codigo, atual->info.nome, atual->info.fone,
                 atual->info.data_nascimento, atual->info.endereco);

        a_inserir(&raiz, atual->info.nome, buffer);
        atual = atual->prox;
    }

    // 2. Exibe os dados em ordem alfabética
    printf("\n--- PESSOAS ORDENADAS POR NOME (BST) ---\n");
    a_em_ordem(raiz);
    printf("----------------------------------------\n\n");

    // 3. Destrói a árvore temporária da memória
    a_liberar(&raiz);
}

// -------------------------------------------------------------
// Integração: Pets (SELECT * FROM pet ORDER BY nome)
// -------------------------------------------------------------

void exibir_pets_ordenado(NoPet *head_pet) {
    if (head_pet == NULL) {
        printf("Nenhum pet cadastrado para ordenar.\n");
        return;
    }

    NoArvore *raiz = criar_arvore();
    NoPet *atual = head_pet;
    char buffer[MAX_INFO];

    while (atual != NULL) {
        snprintf(buffer, sizeof(buffer),
                 "Codigo: %d | Codigo Dono: %d | Nome: %s | Codigo Tipo: %d",
                 atual->info.codigo, atual->info.codigo_pes,
                 atual->info.nome, atual->info.codigo_tipo_pet);

        a_inserir(&raiz, atual->info.nome, buffer);
        atual = atual->prox;
    }

    printf("\n--- PETS ORDENADOS POR NOME (BST) ---\n");
    a_em_ordem(raiz);
    printf("-------------------------------------\n\n");

    a_liberar(&raiz);
}

// -------------------------------------------------------------
// Integração: Tipos de Pet (SELECT * FROM tipo_pet ORDER BY descricao)
// -------------------------------------------------------------

void exibir_tipos_pet_ordenado(NoTipoPet *head_tipo) {
    if (head_tipo == NULL) {
        printf("Nenhum tipo de pet cadastrado para ordenar.\n");
        return;
    }

    NoArvore *raiz = criar_arvore();
    NoTipoPet *atual = head_tipo;
    char buffer[MAX_INFO];

    while (atual != NULL) {
        snprintf(buffer, sizeof(buffer),
                 "Codigo: %d | Descricao: %s",
                 atual->info.codigo, atual->info.descricao);

        a_inserir(&raiz, atual->info.descricao, buffer);
        atual = atual->prox;
    }

    printf("\n--- TIPOS DE PET ORDENADOS POR DESCRICAO (BST) ---\n");
    a_em_ordem(raiz);
    printf("--------------------------------------------------\n\n");

    a_liberar(&raiz);
}