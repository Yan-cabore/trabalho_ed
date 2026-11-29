#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "arvore_pessoa.h"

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

    if (strcasecmp(p.nome, raiz->info.nome) < 0) {
        raiz->esq = inserir_arvore_pessoa(raiz->esq, p);
    } else {
        raiz->dir = inserir_arvore_pessoa(raiz->dir, p);
    }

    return raiz;
}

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

void liberar_arvore_pessoa(NoArvorePessoa *raiz) {
    if (raiz != NULL) {
        liberar_arvore_pessoa(raiz->esq);
        liberar_arvore_pessoa(raiz->dir);
        free(raiz);
    }
}
