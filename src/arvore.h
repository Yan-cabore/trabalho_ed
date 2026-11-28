#ifndef ARVORE_H
#define ARVORE_H

#include "pessoa.h"
#include "pet.h"

#define MAX_CHAVE 100
#define MAX_INFO 256

// -------------------------------------------------------------
// Estrutura do Nó da Árvore Binária de Busca (BST)
// Baseada no modelo 'struct noa' do professor
// -------------------------------------------------------------
typedef struct noa {
    char chave[MAX_CHAVE];        // Campo usado para comparação (nome/descrição)
    char info_formatada[MAX_INFO];// Registro formatado para impressão
    struct noa *esq;
    struct noa *dir;
} NoArvore;

// -------------------------------------------------------------
// Protótipos das Funções Núcleo da Árvore
// -------------------------------------------------------------
NoArvore* criar_arvore(void);
int a_inserir(NoArvore **raiz, const char *chave, const char *info_formatada);
void a_em_ordem(NoArvore *raiz);
void a_liberar(NoArvore **raiz);

// -------------------------------------------------------------
// Protótipos de Integração com as Listas (SELECT ... ORDER BY nome)
// -------------------------------------------------------------
void exibir_pessoas_ordenado(NoPessoa *head_pessoa);
void exibir_pets_ordenado(NoPet *head_pet);
void exibir_tipos_pet_ordenado(NoTipoPet *head_tipo);

#endif  