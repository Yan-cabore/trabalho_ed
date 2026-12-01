#include <stdio.h>
#include <stdlib.h>

#include "fila.h"

/* A fila vazia tem inicio e fim NULL. */
FilaComando *criar_fila(void) {
    FilaComando *fila = malloc(sizeof(*fila));
    if (fila != NULL) {
        fila->inicio = NULL;
        fila->fim = NULL;
    }
    return fila;
}

int fila_vazia(const FilaComando *fila) {
    return fila == NULL || fila->inicio == NULL;
}

int enfileirar(FilaComando *fila, Comando comando) {
    if (fila == NULL) {
        return 0;
    }

    NoComando *novo_no = malloc(sizeof(*novo_no));
    if (novo_no == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar um no da fila.\n");
        return 0;
    }

    novo_no->comando = comando;
    novo_no->prox = NULL;

    /* Se estava vazia, o nó é início; senão, liga-o depois do antigo fim. */
    if (fila->fim == NULL) {
        fila->inicio = novo_no;
    } else {
        fila->fim->prox = novo_no;
    }
    fila->fim = novo_no;
    return 1;
}

int consultar_inicio(const FilaComando *fila, Comando *comando_saida) {
    if (fila_vazia(fila) || comando_saida == NULL) {
        return 0;
    }

    *comando_saida = fila->inicio->comando;
    return 1;
}

/* Remove o nó da frente; a cópia do comando sobrevive ao nó liberado. */
int desenfileirar(FilaComando *fila, Comando *comando_saida) {
    if (fila_vazia(fila)) {
        return 0;
    }

    NoComando *removido = fila->inicio;
    if (comando_saida != NULL) {
        *comando_saida = removido->comando;
    }

    fila->inicio = removido->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(removido);
    return 1;
}

void liberar_fila(FilaComando *fila) {
    if (fila == NULL) {
        return;
    }

    while (desenfileirar(fila, NULL)) {
    }
    free(fila);
}

int triar_fila_geral(
    FilaComando *geral,
    FilaComando *fila_pessoas,
    FilaComando *fila_tipos_pet,
    FilaComando *fila_pets
) {
    Comando comando;

    /* Cada operação sai da fila geral e entra na fila da sua entidade. */
    while (desenfileirar(geral, &comando)) {
        FilaComando *destino;

        switch (comando.entidade) {
            case ENT_PESSOA:
                destino = fila_pessoas;
                break;
            case ENT_TIPO_PET:
                destino = fila_tipos_pet;
                break;
            case ENT_PET:
                destino = fila_pets;
                break;
            default:
                return 0;
        }

        if (!enfileirar(destino, comando)) {
            return 0;
        }
    }

    return 1;
}
