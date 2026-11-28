#ifndef ARVORE_PET_H
#define ARVORE_PET_H

#include "pet.h" // Inclui a struct Pet original

// Nó da árvore binária específico para Pets
typedef struct no_arvore_pet {
    Pet info;
    struct no_arvore_pet *esq;
    struct no_arvore_pet *dir;
} NoArvorePet;

// Protótipos das funções da árvore de pet
NoArvorePet* inserir_arvore_pet(NoArvorePet *raiz, Pet p);
void exibir_arvore_pet_em_ordem(NoArvorePet *raiz);
void liberar_arvore_pet(NoArvorePet *raiz);

#endif