#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

/*
 * Resultado da carga binária:
 *  1 = arquivo lido; 0 = arquivo não existe; -1 = erro de leitura/formato.
 */
typedef enum {
    CARGA_BINARIA_ERRO = -1,
    CARGA_BINARIA_AUSENTE = 0,
    CARGA_BINARIA_OK = 1
} ResultadoCargaBinaria;

#endif
