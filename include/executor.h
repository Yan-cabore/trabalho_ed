#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "fila.h"
#include "hash.h"
#include "pessoa.h"
#include "pet.h"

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
