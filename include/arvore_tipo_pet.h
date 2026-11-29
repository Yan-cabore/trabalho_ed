#ifndef ARVORE_TIPO_PET_H
#define ARVORE_TIPO_PET_H

#include "pet.h"

typedef struct no_arvore_tipo_pet {
    TipoPet info;
    struct no_arvore_tipo_pet *esq;
    struct no_arvore_tipo_pet *dir;
} NoArvoreTipoPet;

NoArvoreTipoPet* inserir_arvore_tipo_pet(NoArvoreTipoPet *raiz, TipoPet tp);
void exibir_arvore_tipo_pet_em_ordem(NoArvoreTipoPet *raiz);
void liberar_arvore_tipo_pet(NoArvoreTipoPet *raiz);

#endif