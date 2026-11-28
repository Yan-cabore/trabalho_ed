#ifndef ARVORE_TIPO_PET_H
#define ARVORE_TIPO_PET_H

#include "pet.h" // Inclui a struct Pet original

// Nó da árvore binária específico para Tipos de Pets
typedef struct no_arvore_tipo_pet {
    TipoPet info;
    struct no_arvore_tipo_pet *esq;
    struct no_arvore_tipo_pet *dir;
} NoArvoreTipoPet;

// Protótipos das funções da árvore de tipo de pet
NoArvoreTipoPet* inserir_arvore_tipo_pet(NoArvoreTipoPet *raiz, TipoPet tp);
void exibir_arvore_tipo_pet_em_ordem(NoArvoreTipoPet *raiz);
void liberar_arvore_tipo_pet(NoArvoreTipoPet *raiz);

#endif