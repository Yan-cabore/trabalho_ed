#include <stdio.h>
#include <string.h>

#include "executor.h"
#include "tipo_pet.h"

/* Converte o comando estruturado em uma chamada ao módulo da entidade. */
static void executar_comando(
    const Comando *comando,
    NoPessoa **pessoas,
    NoTipoPet **tipos_pet,
    NoPet **pets,
    IndicesHash *indices
) {
    printf("\n[EXEC] %s", comando->sql_original);
    if (strchr(comando->sql_original, '\n') == NULL) {
        putchar('\n');
    }

    /* A entidade escolhe a lista; a operação escolhe a ação nessa lista. */
    switch (comando->entidade) {
        case ENT_PESSOA:
            if (comando->op == OP_INSERT) {
                Pessoa pessoa = {0};
                pessoa.codigo = comando->codigo;
                snprintf(pessoa.nome, sizeof(pessoa.nome), "%s", comando->nome);
                snprintf(pessoa.fone, sizeof(pessoa.fone), "%s", comando->fone);
                snprintf(pessoa.data_nascimento, sizeof(pessoa.data_nascimento),
                         "%s", comando->data_nascimento);
                snprintf(pessoa.endereco, sizeof(pessoa.endereco), "%s",
                         comando->endereco);
                inserir_pessoa(pessoas, indices, pessoa);
            } else if (comando->op == OP_UPDATE) {
                Pessoa pessoa = {0};
                pessoa.codigo = comando->codigo;
                if (comando->has_nome) {
                    snprintf(pessoa.nome, sizeof(pessoa.nome), "%s", comando->nome);
                }
                if (comando->has_fone) {
                    snprintf(pessoa.fone, sizeof(pessoa.fone), "%s", comando->fone);
                }
                if (comando->has_data_nascimento) {
                    snprintf(pessoa.data_nascimento,
                             sizeof(pessoa.data_nascimento), "%s",
                             comando->data_nascimento);
                }
                if (comando->has_endereco) {
                    snprintf(pessoa.endereco, sizeof(pessoa.endereco), "%s",
                             comando->endereco);
                }
                atualizar_pessoa(*pessoas, indices, pessoa, comando->has_nome,
                                 comando->has_fone,
                                 comando->has_data_nascimento,
                                 comando->has_endereco);
            } else if (comando->op == OP_DELETE) {
                remover_pessoa(pessoas, indices, comando->codigo, *pets);
            } else if (comando->op == OP_SELECT) {
                if (comando->ordenacao != ORDENACAO_NENHUMA) {
                    processar_select_pessoa_order_by_nome(
                        *pessoas, comando->tem_filtro_codigo,
                        comando->codigo_filtro);
                } else if (comando->tem_filtro_codigo) {
                    exibir_pessoa_por_codigo(
                        *pessoas, indices, comando->codigo_filtro);
                } else {
                    exibir_pessoas(*pessoas);
                }
            }
            break;

        case ENT_TIPO_PET:
            if (comando->op == OP_INSERT) {
                TipoPet tipo = {0};
                tipo.codigo = comando->codigo;
                snprintf(tipo.descricao, sizeof(tipo.descricao), "%s",
                         comando->descricao);
                inserir_tipo_pet(tipos_pet, indices, tipo);
            } else if (comando->op == OP_UPDATE) {
                TipoPet tipo = {0};
                tipo.codigo = comando->codigo;
                if (comando->has_descricao) {
                    snprintf(tipo.descricao, sizeof(tipo.descricao), "%s",
                             comando->descricao);
                }
                atualizar_tipo_pet(*tipos_pet, indices, tipo);
            } else if (comando->op == OP_DELETE) {
                remover_tipo_pet(tipos_pet, indices, comando->codigo, *pets);
            } else if (comando->op == OP_SELECT) {
                if (comando->ordenacao != ORDENACAO_NENHUMA) {
                    processar_select_tipo_pet_order_by_descricao(
                        *tipos_pet, comando->tem_filtro_codigo,
                        comando->codigo_filtro);
                } else if (comando->tem_filtro_codigo) {
                    exibir_tipo_pet_por_codigo(*tipos_pet, indices,
                                               comando->codigo_filtro);
                } else {
                    exibir_tipos_pet(*tipos_pet);
                }
            }
            break;

        case ENT_PET:
            if (comando->op == OP_INSERT) {
                Pet pet = {0};
                pet.codigo = comando->codigo;
                pet.codigo_pes = comando->codigo_pes;
                pet.codigo_tipo_pet = comando->codigo_tipo_pet;
                snprintf(pet.nome, sizeof(pet.nome), "%s", comando->nome);
                inserir_pet(pets, indices, pet);
            } else if (comando->op == OP_UPDATE) {
                Pet pet = {0};
                pet.codigo = comando->codigo;
                if (comando->has_nome) {
                    snprintf(pet.nome, sizeof(pet.nome), "%s", comando->nome);
                }
                if (comando->has_codigo_pes) {
                    pet.codigo_pes = comando->codigo_pes;
                }
                if (comando->has_codigo_tipo_pet) {
                    pet.codigo_tipo_pet = comando->codigo_tipo_pet;
                }
                atualizar_pet(*pets, indices, pet, comando->has_nome,
                              comando->has_codigo_pes,
                              comando->has_codigo_tipo_pet);
            } else if (comando->op == OP_DELETE) {
                remover_pet(pets, indices, comando->codigo);
            } else if (comando->op == OP_SELECT) {
                if (comando->ordenacao != ORDENACAO_NENHUMA) {
                    processar_select_pet_order_by_nome(
                        *pets, comando->tem_filtro_codigo,
                        comando->codigo_filtro);
                } else if (comando->tem_filtro_codigo) {
                    exibir_pet_por_codigo(
                        *pets, indices, comando->codigo_filtro);
                } else {
                    exibir_pets(*pets);
                }
            }
            break;

        default:
            fprintf(stderr, "Comando com entidade desconhecida ignorado.\n");
            break;
    }
}

void executar_filas_especificas(
    FilaComando *fila_pessoas,
    FilaComando *fila_tipos_pet,
    FilaComando *fila_pets,
    NoPessoa **pessoas,
    NoTipoPet **tipos_pet,
    NoPet **pets,
    IndicesHash *indices
) {
    FilaComando *filas[] = {fila_pessoas, fila_tipos_pet, fila_pets};

    /*
     * As filas são específicas por entidade, mas ordem_script permite
     * preservar a sequência global e as dependências entre comandos.
     */
    while (!fila_vazia(fila_pessoas) ||
           !fila_vazia(fila_tipos_pet) ||
           !fila_vazia(fila_pets)) {
        size_t escolhida = 0;
        Comando menor_ordem;
        int encontrou = 0;

        /* Olha apenas a frente de cada fila e escolhe a mais antiga. */
        for (size_t i = 0; i < sizeof(filas) / sizeof(filas[0]); i++) {
            Comando frente;
            if (consultar_inicio(filas[i], &frente) &&
                (!encontrou || frente.ordem_script < menor_ordem.ordem_script)) {
                menor_ordem = frente;
                escolhida = i;
                encontrou = 1;
            }
        }

        if (!encontrou) {
            break;
        }

        Comando comando;
        if (desenfileirar(filas[escolhida], &comando)) {
            executar_comando(&comando, pessoas, tipos_pet, pets, indices);
        }
    }
}
