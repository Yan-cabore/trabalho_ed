#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "fila.h"
#include "hash.h"
#include "pessoa.h"
#include "pet.h"

/*
 * Executa o próximo comando entre as filas de entidade, escolhendo a menor
 * ordem_script para preservar a sequência global do script.
 */
void executar_filas_especificas(
    FilaComando *fila_pessoas,
    FilaComando *fila_tipos_pet,
    FilaComando *fila_pets,
    NoPessoa **pessoas,
    NoTipoPet **tipos_pet,
    NoPet **pets,
    IndicesHash *indices
);

#endif
