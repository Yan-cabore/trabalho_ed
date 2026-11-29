#ifndef PET_H
#define PET_H

#include "pessoa.h"

#define MAX_STRING 100

typedef struct tipo_pet {
    int codigo;
    char descricao[MAX_STRING];
} TipoPet;

typedef struct no_tipo_pet {
    TipoPet info;
    struct no_tipo_pet *ant;
    struct no_tipo_pet *prox;
} NoTipoPet;

typedef struct pet {
    int codigo;
    int codigo_pes;
    char nome[MAX_STRING];
    int codigo_tipo_pet;
} Pet;

typedef struct no_pet {
    Pet info;
    struct no_pet *ant;
    struct no_pet *prox;
} NoPet;

NoTipoPet* criar_lista_tipo_pet(void);

int inserir_tipo_pet(NoTipoPet **head, TipoPet tp);

NoTipoPet* buscar_tipo_pet_por_codigo(NoTipoPet *head, int codigo);

int atualizar_tipo_pet(NoTipoPet *head, TipoPet tp);

int remover_tipo_pet(NoTipoPet **head, int codigo, NoPet *head_pet);

void exibir_tipos_pet(NoTipoPet *head);

void liberar_lista_tipo_pet(NoTipoPet **head);

int carregar_tipos_pet_arquivo(NoTipoPet **head, const char *filepath);

int salvar_tipos_pet_arquivo(NoTipoPet *head, const char *filepath);

void processar_select_tipo_pet_order_by_descricao(NoTipoPet *head_tipo_pet);

NoPet* criar_lista_pet(void);

int inserir_pet(NoPet **head_pet, Pet p, NoPessoa *head_pessoa, NoTipoPet *head_tipo);

NoPet* buscar_pet_por_codigo(NoPet *head, int codigo);

int atualizar_pet(NoPet *head_pet, Pet p, NoPessoa *head_pessoa, NoTipoPet *head_tipo);

int remover_pet(NoPet **head, int codigo);

int possui_pets_associados(NoPet *head_pet, int codigo_pes);

void exibir_pets(NoPet *head);

void liberar_lista_pet(NoPet **head);

int carregar_pets_arquivo(NoPet **head, const char *filepath);

int salvar_pets_arquivo(NoPet *head, const char *filepath);

void processar_select_pet_order_by_nome(NoPet *head_pet);

#endif
