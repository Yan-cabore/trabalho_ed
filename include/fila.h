#ifndef FILA_H
#define FILA_H

#include "comando.h"

typedef struct no_comando {
    Comando comando;
    struct no_comando *prox;
} NoComando;

typedef struct fila_comando {
    NoComando *inicio;
    NoComando *fim;
} FilaComando;

FilaComando *criar_fila(void);
int fila_vazia(const FilaComando *fila);
int enfileirar(FilaComando *fila, Comando comando);
int desenfileirar(FilaComando *fila, Comando *comando_saida);

int consultar_inicio(const FilaComando *fila, Comando *comando_saida);
void liberar_fila(FilaComando *fila);

int triar_fila_geral(
    FilaComando *geral,
    FilaComando *fila_pessoas,
    FilaComando *fila_tipos_pet,
    FilaComando *fila_pets
);

#endif
