#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "arvore_tipo_pet.h"

NoArvoreTipoPet* inserir_arvore_tipo_pet(NoArvoreTipoPet *raiz, TipoPet tp) {
    if (raiz == NULL) {
        NoArvoreTipoPet *novo = (NoArvoreTipoPet*) malloc(sizeof(NoArvoreTipoPet));
        if (novo != NULL) {
            novo->info = tp;
            novo->esq = NULL;
            novo->dir = NULL;
        }
        return novo;
    }

    // Compara alfabeticamente os nomes
    if (strcasecmp(tp.descricao, raiz->info.descricao) < 0) {
        raiz->esq = inserir_arvore_tipo_pet(raiz->esq, tp);
    } else {
        raiz->dir = inserir_arvore_tipo_pet(raiz->dir, tp);
    }

    return raiz;
}

void exibir_arvore_tipo_pet_em_ordem(NoArvoreTipoPet *raiz) {
    if (raiz != NULL) {
        exibir_arvore_tipo_pet_em_ordem(raiz->esq);
        
        printf("Codigo: %d | Descrição: %s\n",
               raiz->info.codigo,
               raiz->info.descricao);
               
        exibir_arvore_tipo_pet_em_ordem(raiz->dir);
    }
}

void liberar_arvore_tipo_pet(NoArvoreTipoPet *raiz) {
    if (raiz != NULL) {
        liberar_arvore_tipo_pet(raiz->esq);
        liberar_arvore_tipo_pet(raiz->dir);
        free(raiz);
    }
}
