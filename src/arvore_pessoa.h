#ifndef ARVORE_PESSOA_H
#define ARVORE_PESSOA_H

#include "pessoa.h" // Inclui a struct Pessoa original

// Nó da árvore binária específico para Pessoas
typedef struct no_arvore_pessoa {
    Pessoa info;
    struct no_arvore_pessoa *esq;
    struct no_arvore_pessoa *dir;
} NoArvorePessoa;

// Protótipos das funções da árvore de pessoa
NoArvorePessoa* inserir_arvore_pessoa(NoArvorePessoa *raiz, Pessoa p);
void exibir_arvore_pessoa_em_ordem(NoArvorePessoa *raiz);
void liberar_arvore_pessoa(NoArvorePessoa *raiz);

#endif