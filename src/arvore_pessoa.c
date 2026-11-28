#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "arvore_pessoa.h"

// Insere na árvore comparando alfabeticamente os nomes das pessoas
NoArvorePessoa* inserir_arvore_pessoa(NoArvorePessoa *raiz, Pessoa p) {
    if (raiz == NULL) {
        NoArvorePessoa *novo = (NoArvorePessoa*) malloc(sizeof(NoArvorePessoa));
        if (novo != NULL) {
            novo->info = p;
            novo->esq = NULL;
            novo->dir = NULL;
        }
        return novo;
    }

    // Compara o nome da pessoa atual com o nome da raiz (ordem alfabética)
    if (strcasecmp(p.nome, raiz->info.nome) < 0) {
        raiz->esq = inserir_arvore_pessoa(raiz->esq, p);
    } else {
        raiz->dir = inserir_arvore_pessoa(raiz->dir, p);
    }

    return raiz;
}

// Percurso Em-Ordem (Esquerda -> Raiz -> Direita) para exibir ordenado por nome
void exibir_arvore_pessoa_em_ordem(NoArvorePessoa *raiz) {
    if (raiz != NULL) {
        exibir_arvore_pessoa_em_ordem(raiz->esq);
        
        printf("Codigo: %d | Nome: %s | Fone: %s | Nasc: %s | Endereco: %s\n",
               raiz->info.codigo,
               raiz->info.nome,
               raiz->info.fone,
               raiz->info.data_nascimento,
               raiz->info.endereco);
               
        exibir_arvore_pessoa_em_ordem(raiz->dir);
    }
}

// Libera recursivamente a memória alocada para a árvore de pessoas
void liberar_arvore_pessoa(NoArvorePessoa *raiz) {
    if (raiz != NULL) {
        liberar_arvore_pessoa(raiz->esq);
        liberar_arvore_pessoa(raiz->dir);
        free(raiz);
    }
}
