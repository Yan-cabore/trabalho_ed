#ifndef FILA_H
#define FILA_H

#include "comando.h"

/* Um nó contém uma cópia completa do comando e o elo para o próximo. */
typedef struct no_comando {
    Comando comando;
    struct no_comando *prox;
} NoComando;

/* Fila FIFO: inicio sai primeiro; fim recebe novos comandos. */
typedef struct fila_comando {
    NoComando *inicio;
    NoComando *fim;
} FilaComando;

/* Cria uma fila vazia; inserção e remoção são operações FIFO. */
FilaComando *criar_fila(void);
int fila_vazia(const FilaComando *fila);
int enfileirar(FilaComando *fila, Comando comando);
int desenfileirar(FilaComando *fila, Comando *comando_saida);
/* Consulta sem remover o primeiro elemento (usado para mesclar filas por ordem). */
int consultar_inicio(const FilaComando *fila, Comando *comando_saida);
void liberar_fila(FilaComando *fila);

/* Distribui comandos conforme entidade, preservando a ordem em cada fila. */
int triar_fila_geral(
    FilaComando *geral,
    FilaComando *fila_pessoas,
    FilaComando *fila_tipos_pet,
    FilaComando *fila_pets
);

#endif
