#ifndef ARVORE_H
#define ARVORE_H

#include "pessoa.h"

#define ARVORE_MAX_LINHA 512

/*
 * BST temporária para exibição ordenada:
 * chave controla a posição e linha contém o registro já formatado.
 */
typedef struct no_arvore {
    char chave[MAX_STRING];
    char linha[ARVORE_MAX_LINHA];
    struct no_arvore *esq;
    struct no_arvore *dir;
} NoArvore;

NoArvore *inserir_arvore(NoArvore *raiz, const char *chave, const char *linha);
void exibir_arvore_em_ordem(NoArvore *raiz);
void liberar_arvore(NoArvore *raiz);

#endif
