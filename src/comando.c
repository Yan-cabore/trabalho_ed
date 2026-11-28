#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "comando.h"

static const char *buscar_ci(const char *texto, const char *termo) {
    size_t tamanho = strlen(termo);

    if (tamanho == 0) {
        return texto;
    }

    for (const char *atual = texto; *atual != '\0'; atual++) {
        if (strncasecmp(atual, termo, tamanho) == 0) {
            return atual;
        }
    }

    return NULL;
}

static const char *pular_espacos(const char *texto) {
    while (*texto != '\0' && isspace((unsigned char)*texto)) {
        texto++;
    }
    return texto;
}

static void remover_espacos_externos(char *texto) {
    char *inicio = texto;
    while (*inicio != '\0' && isspace((unsigned char)*inicio)) {
        inicio++;
    }
    size_t tamanho = strlen(inicio);

    while (tamanho > 0 && isspace((unsigned char)inicio[tamanho - 1])) {
        inicio[--tamanho] = '\0';
    }

    if (inicio != texto) {
        memmove(texto, inicio, tamanho + 1);
    }
}

static EntidadeAlvo identificar_entidade(const char *trecho) {
    char tabela[32];
    size_t tamanho = 0;

    while (*trecho != '\0' &&
           !isspace((unsigned char)*trecho) &&
           *trecho != '(' &&
           *trecho != ';') {
        if (tamanho + 1 < sizeof(tabela)) {
            tabela[tamanho++] = *trecho;
        }
        trecho++;
    }
    tabela[tamanho] = '\0';

    if (strcasecmp(tabela, "pessoa") == 0) {
        return ENT_PESSOA;
    }
    if (strcasecmp(tabela, "tipo_pet") == 0) {
        return ENT_TIPO_PET;
    }
    if (strcasecmp(tabela, "pet") == 0) {
        return ENT_PET;
    }

    return ENT_DESCONHECIDA;
}

static int extrair_valor_texto(
    const char *sql,
    const char *campo,
    char *destino,
    size_t capacidade
) {
    const char *atual = sql;
    size_t tamanho_campo = strlen(campo);

    while ((atual = buscar_ci(atual, campo)) != NULL) {
        const char *valor = atual + tamanho_campo;
        while (isspace((unsigned char)*valor)) {
            valor++;
        }

        if (*valor == '=') {
            valor++;
            while (isspace((unsigned char)*valor)) {
                valor++;
            }

            if (*valor != '\'') {
                return 0;
            }

            const char *fim = strchr(++valor, '\'');
            if (fim == NULL) {
                return 0;
            }

            size_t tamanho = (size_t)(fim - valor);
            if (tamanho >= capacidade) {
                tamanho = capacidade - 1;
            }
            memcpy(destino, valor, tamanho);
            destino[tamanho] = '\0';
            return 1;
        }

        atual += tamanho_campo;
    }

    return 0;
}

static int extrair_valor_inteiro(
    const char *sql,
    const char *campo,
    int *destino
) {
    const char *atual = sql;
    size_t tamanho_campo = strlen(campo);

    while ((atual = buscar_ci(atual, campo)) != NULL) {
        const char *valor = atual + tamanho_campo;
        while (isspace((unsigned char)*valor)) {
            valor++;
        }

        if (*valor == '=') {
            char *fim;
            long numero;

            valor = pular_espacos(valor + 1);
            numero = strtol(valor, &fim, 10);
            if (fim == valor || numero < 0 || numero > 2147483647L) {
                return 0;
            }

            *destino = (int)numero;
            return 1;
        }

        atual += tamanho_campo;
    }

    return 0;
}

FilaComando *criar_fila(void) {
    FilaComando *fila = malloc(sizeof(*fila));
    if (fila != NULL) {
        fila->inicio = NULL;
        fila->fim = NULL;
        fila->quantidade = 0;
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

    NoComando *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        fprintf(stderr, "Erro: falha ao alocar comando na fila.\n");
        return 0;
    }

    novo->info = comando;
    novo->prox = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
    }
    fila->fim = novo;
    fila->quantidade++;
    return 1;
}

int desenfileirar(FilaComando *fila, Comando *comando_saida) {
    if (fila_vazia(fila)) {
        return 0;
    }

    NoComando *removido = fila->inicio;
    if (comando_saida != NULL) {
        *comando_saida = removido->info;
    }

    fila->inicio = removido->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(removido);
    fila->quantidade--;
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

int parse_comando_sql(const char *linha_sql, Comando *comando_saida) {
    char sql[MAX_SQL];
    char *sql_limpo;
    const char *trecho_tabela;
    const char *valores;

    if (linha_sql == NULL || comando_saida == NULL) {
        return 0;
    }

    memset(comando_saida, 0, sizeof(*comando_saida));
    snprintf(comando_saida->sql_original,
             sizeof(comando_saida->sql_original),
             "%s",
             linha_sql);
    snprintf(sql, sizeof(sql), "%s", linha_sql);
    remover_espacos_externos(sql);
    sql_limpo = sql;

    if (*sql_limpo == '\0' || strncmp(sql_limpo, "--", 2) == 0 ||
        *sql_limpo == '#') {
        return 0;
    }

    if (strncasecmp(sql_limpo, "INSERT INTO", 11) == 0) {
        comando_saida->op = OP_INSERT;
        trecho_tabela = pular_espacos(sql_limpo + 11);
        comando_saida->entidade = identificar_entidade(trecho_tabela);
        valores = buscar_ci(sql_limpo, "VALUES");
        if (valores == NULL) {
            return 0;
        }

        switch (comando_saida->entidade) {
            case ENT_PESSOA:
                return sscanf(valores,
                              "VALUES (%d, '%99[^']', '%99[^']', '%10[^']', '%99[^']')",
                              &comando_saida->codigo,
                              comando_saida->nome,
                              comando_saida->fone,
                              comando_saida->data_nascimento,
                              comando_saida->endereco) == 5;
            case ENT_TIPO_PET:
                return sscanf(valores,
                              "VALUES (%d, '%99[^']')",
                              &comando_saida->codigo,
                              comando_saida->descricao) == 2;
            case ENT_PET:
                return sscanf(valores,
                              "VALUES (%d, %d, '%99[^']', %d)",
                              &comando_saida->codigo,
                              &comando_saida->codigo_pes,
                              comando_saida->nome,
                              &comando_saida->codigo_tipo_pet) == 4;
            default:
                return 0;
        }
    }

    if (strncasecmp(sql_limpo, "SELECT", 6) == 0) {
        const char *from = buscar_ci(sql_limpo, "FROM");
        if (from == NULL) {
            return 0;
        }

        comando_saida->op = OP_SELECT;
        comando_saida->entidade = identificar_entidade(pular_espacos(from + 4));
        comando_saida->order_by_nome =
            buscar_ci(sql_limpo, "ORDER BY nome") != NULL ||
            buscar_ci(sql_limpo, "ORDER BY descricao") != NULL;
        return comando_saida->entidade != ENT_DESCONHECIDA;
    }

    if (strncasecmp(sql_limpo, "DELETE FROM", 11) == 0) {
        comando_saida->op = OP_DELETE;
        trecho_tabela = pular_espacos(sql_limpo + 11);
        comando_saida->entidade = identificar_entidade(trecho_tabela);
        return comando_saida->entidade != ENT_DESCONHECIDA &&
               extrair_valor_inteiro(sql_limpo, "codigo", &comando_saida->codigo);
    }

    if (strncasecmp(sql_limpo, "UPDATE", 6) == 0) {
        comando_saida->op = OP_UPDATE;
        trecho_tabela = pular_espacos(sql_limpo + 6);
        comando_saida->entidade = identificar_entidade(trecho_tabela);
        if (comando_saida->entidade == ENT_DESCONHECIDA ||
            !extrair_valor_inteiro(sql_limpo, "codigo", &comando_saida->codigo)) {
            return 0;
        }

        comando_saida->has_nome =
            extrair_valor_texto(sql_limpo, "nome", comando_saida->nome,
                                sizeof(comando_saida->nome));
        comando_saida->has_fone =
            extrair_valor_texto(sql_limpo, "fone", comando_saida->fone,
                                sizeof(comando_saida->fone));
        comando_saida->has_data_nascimento =
            extrair_valor_texto(sql_limpo, "data_nascimento",
                                comando_saida->data_nascimento,
                                sizeof(comando_saida->data_nascimento));
        comando_saida->has_endereco =
            extrair_valor_texto(sql_limpo, "endereco", comando_saida->endereco,
                                sizeof(comando_saida->endereco));
        comando_saida->has_descricao =
            extrair_valor_texto(sql_limpo, "descricao", comando_saida->descricao,
                                sizeof(comando_saida->descricao));
        comando_saida->has_codigo_pes =
            extrair_valor_inteiro(sql_limpo, "codigo_pes",
                                  &comando_saida->codigo_pes);
        comando_saida->has_codigo_tipo_pet =
            extrair_valor_inteiro(sql_limpo, "codigo_tipo_pet",
                                  &comando_saida->codigo_tipo_pet);

        return comando_saida->has_nome || comando_saida->has_fone ||
               comando_saida->has_data_nascimento || comando_saida->has_endereco ||
               comando_saida->has_descricao || comando_saida->has_codigo_pes ||
               comando_saida->has_codigo_tipo_pet;
    }

    return 0;
}

int ler_script_arquivo(const char *caminho, FilaComando *fila_geral) {
    FILE *arquivo;
    char linha[MAX_SQL];
    Comando comando;
    int quantidade = 0;

    if (caminho == NULL || fila_geral == NULL) {
        return 0;
    }

    arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        fprintf(stderr, "Aviso: nao foi possivel abrir o script '%s'.\n", caminho);
        return 0;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (parse_comando_sql(linha, &comando)) {
            if (!enfileirar(fila_geral, comando)) {
                fclose(arquivo);
                return 0;
            }
            quantidade++;
        }
    }

    if (ferror(arquivo)) {
        fclose(arquivo);
        fprintf(stderr, "Erro ao ler o script '%s'.\n", caminho);
        return 0;
    }

    fclose(arquivo);
    printf("Script lido: %d comandos enfileirados.\n", quantidade);
    return 1;
}

void triar_fila_geral(
    FilaComando *geral,
    FilaComando *fila_pessoa,
    FilaComando *fila_tipo_pet,
    FilaComando *fila_pet
) {
    Comando comando;

    while (desenfileirar(geral, &comando)) {
        FilaComando *destino = NULL;
        switch (comando.entidade) {
            case ENT_PESSOA:
                destino = fila_pessoa;
                break;
            case ENT_TIPO_PET:
                destino = fila_tipo_pet;
                break;
            case ENT_PET:
                destino = fila_pet;
                break;
            default:
                break;
        }

        if (destino != NULL) {
            enfileirar(destino, comando);
        }
    }
}

void executar_fila_especifica(
    FilaComando *fila,
    NoPessoa **pessoas,
    NoTipoPet **tipos_pet,
    NoPet **pets
) {
    Comando comando;

    while (desenfileirar(fila, &comando)) {
        printf("\n[EXEC] %s", comando.sql_original);
        if (strchr(comando.sql_original, '\n') == NULL) {
            putchar('\n');
        }

        switch (comando.entidade) {
            case ENT_PESSOA:
                if (comando.op == OP_INSERT) {
                    Pessoa pessoa = {0};
                    pessoa.codigo = comando.codigo;
                    snprintf(pessoa.nome, sizeof(pessoa.nome), "%s", comando.nome);
                    snprintf(pessoa.fone, sizeof(pessoa.fone), "%s", comando.fone);
                    snprintf(pessoa.data_nascimento, sizeof(pessoa.data_nascimento),
                             "%s", comando.data_nascimento);
                    snprintf(pessoa.endereco, sizeof(pessoa.endereco), "%s",
                             comando.endereco);
                    inserir_pessoa(pessoas, pessoa);
                } else if (comando.op == OP_UPDATE) {
                    Pessoa pessoa = {0};
                    pessoa.codigo = comando.codigo;
                    if (comando.has_nome) {
                        snprintf(pessoa.nome, sizeof(pessoa.nome), "%s", comando.nome);
                    }
                    if (comando.has_fone) {
                        snprintf(pessoa.fone, sizeof(pessoa.fone), "%s", comando.fone);
                    }
                    if (comando.has_data_nascimento) {
                        snprintf(pessoa.data_nascimento,
                                 sizeof(pessoa.data_nascimento), "%s",
                                 comando.data_nascimento);
                    }
                    if (comando.has_endereco) {
                        snprintf(pessoa.endereco, sizeof(pessoa.endereco), "%s",
                                 comando.endereco);
                    }
                    atualizar_pessoa(*pessoas, pessoa);
                } else if (comando.op == OP_DELETE) {
                    remover_pessoa(pessoas, comando.codigo, *pets);
                } else if (comando.op == OP_SELECT) {
                    if (comando.order_by_nome) {
                        processar_select_pessoa_order_by_nome(*pessoas);
                    } else {
                        exibir_pessoas(*pessoas);
                    }
                }
                break;

            case ENT_TIPO_PET:
                if (comando.op == OP_INSERT) {
                    TipoPet tipo = {0};
                    tipo.codigo = comando.codigo;
                    snprintf(tipo.descricao, sizeof(tipo.descricao), "%s",
                             comando.descricao);
                    inserir_tipo_pet(tipos_pet, tipo);
                } else if (comando.op == OP_UPDATE) {
                    TipoPet tipo = {0};
                    tipo.codigo = comando.codigo;
                    if (comando.has_descricao) {
                        snprintf(tipo.descricao, sizeof(tipo.descricao), "%s",
                                 comando.descricao);
                    }
                    atualizar_tipo_pet(*tipos_pet, tipo);
                } else if (comando.op == OP_DELETE) {
                    remover_tipo_pet(tipos_pet, comando.codigo, *pets);
                } else if (comando.op == OP_SELECT) {
                    if (comando.order_by_nome) {
                        processar_select_tipo_pet_order_by_descricao(*tipos_pet);
                    } else {
                        exibir_tipos_pet(*tipos_pet);
                    }
                }
                break;

            case ENT_PET:
                if (comando.op == OP_INSERT) {
                    Pet pet = {0};
                    pet.codigo = comando.codigo;
                    pet.codigo_pes = comando.codigo_pes;
                    pet.codigo_tipo_pet = comando.codigo_tipo_pet;
                    snprintf(pet.nome, sizeof(pet.nome), "%s", comando.nome);
                    inserir_pet(pets, pet, *pessoas, *tipos_pet);
                } else if (comando.op == OP_UPDATE) {
                    Pet pet = {0};
                    pet.codigo = comando.codigo;
                    if (comando.has_nome) {
                        snprintf(pet.nome, sizeof(pet.nome), "%s", comando.nome);
                    }
                    if (comando.has_codigo_pes) {
                        pet.codigo_pes = comando.codigo_pes;
                    }
                    if (comando.has_codigo_tipo_pet) {
                        pet.codigo_tipo_pet = comando.codigo_tipo_pet;
                    }
                    atualizar_pet(*pets, pet, *pessoas, *tipos_pet);
                } else if (comando.op == OP_DELETE) {
                    remover_pet(pets, comando.codigo);
                } else if (comando.op == OP_SELECT) {
                    if (comando.order_by_nome) {
                        processar_select_pet_order_by_nome(*pets);
                    } else {
                        exibir_pets(*pets);
                    }
                }
                break;

            default:
                break;
        }
    }
}
