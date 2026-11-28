#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "arvore_pet.h"

NoArvorePet* inserir_arvore_pet(NoArvorePet *raiz, Pet p) {
    if (raiz == NULL) {
        NoArvorePet *novo = (NoArvorePet*) malloc(sizeof(NoArvorePet));
        if (novo != NULL) {
            novo->info = p;
            novo->esq = NULL;
            novo->dir = NULL;
        }
        return novo;
    }

    // Compara alfabeticamente os nomes
    if (strcasecmp(p.nome, raiz->info.nome) < 0) {
        raiz->esq = inserir_arvore_pet(raiz->esq, p);
    } else {
        raiz->dir = inserir_arvore_pet(raiz->dir, p);
    }

    return raiz;
}

void exibir_arvore_pet_em_ordem(NoArvorePet *raiz) {
    if (raiz != NULL) {
        exibir_arvore_pet_em_ordem(raiz->esq);
        
        printf("Codigo: %d | Dono: %d | Nome: %s | Tipo: %d\n",
               raiz->info.codigo,
               raiz->info.codigo_pes,
               raiz->info.nome,
               raiz->info.codigo_tipo_pet);
               
        exibir_arvore_pet_em_ordem(raiz->dir);
    }
}

void liberar_arvore_pet(NoArvorePet *raiz) {
    if (raiz != NULL) {
        liberar_arvore_pet(raiz->esq);
        liberar_arvore_pet(raiz->dir);
        free(raiz);
    }
}
