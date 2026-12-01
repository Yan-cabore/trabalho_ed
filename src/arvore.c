#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

#include "arvore.h"

/* Insere pela chave; nomes iguais ficam na subárvore direita. */
NoArvore *inserir_arvore(NoArvore *raiz, const char *chave, const char *linha) {
    if (raiz == NULL) {
        NoArvore *novo_no = malloc(sizeof(*novo_no));
        if (novo_no == NULL) {
            return NULL;
        }

        snprintf(novo_no->chave, sizeof(novo_no->chave), "%s", chave);
        snprintf(novo_no->linha, sizeof(novo_no->linha), "%s", linha);
        novo_no->esq = NULL;
        novo_no->dir = NULL;
        return novo_no;
    }

    if (strcasecmp(chave, raiz->chave) < 0) {
        NoArvore *esquerda = inserir_arvore(raiz->esq, chave, linha);
        if (esquerda != NULL) {
            raiz->esq = esquerda;
        }
    } else {
        NoArvore *direita = inserir_arvore(raiz->dir, chave, linha);
        if (direita != NULL) {
            raiz->dir = direita;
        }
    }

    return raiz;
}

/* Percurso em ordem: esquerda, nó, direita — produz a saída ordenada. */
void exibir_arvore_em_ordem(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }

    exibir_arvore_em_ordem(raiz->esq);
    puts(raiz->linha);
    exibir_arvore_em_ordem(raiz->dir);
}

/* Liberação em pós-ordem para não perder os ponteiros dos filhos. */
void liberar_arvore(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }

    liberar_arvore(raiz->esq);
    liberar_arvore(raiz->dir);
    free(raiz);
}
