#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "comando.h"
#include "arvore.h"

// -------------------------------------------------------------
// Operações da Fila FIFO (Simplesmente Encadeada)
// -------------------------------------------------------------

FilaComando* criar_fila(void) {
    FilaComando *f = (FilaComando*) malloc(sizeof(FilaComando));
    if (f != NULL) {
        f->inicio = NULL;
        f->fim = NULL;
        f->quantidade = 0;
    }
    return f;
}

int fila_vazia(FilaComando *f) {
    return (f == NULL || f->inicio == NULL);
}

int enfileirar(FilaComando *f, Comando cmd) {
    if (f == NULL) return 0;

    NoComando *novo = (NoComando*) malloc(sizeof(NoComando));
    if (novo == NULL) {
        printf("Erro: Falha de alocacao para no da fila.\n");
        return 0;
    }

    novo->info = cmd;
    novo->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
    f->quantidade++;
    return 1;
}

int desenfileirar(FilaComando *f, Comando *cmd_out) {
    if (fila_vazia(f)) return 0;

    NoComando *temp = f->inicio;
    if (cmd_out != NULL) {
        *cmd_out = temp->info;
    }

    f->inicio = f->inicio->prox;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    free(temp);
    f->quantidade--;
    return 1;
}

void liberar_fila(FilaComando *f) {
    if (f == NULL) return;
    Comando temp;
    while (!fila_vazia(f)) {
        desenfileirar(f, &temp);
    }
    free(f);
}

// -------------------------------------------------------------
// Parser de Comando SQL-like
// -------------------------------------------------------------

// Função auxiliar para remover espaços antes e depois da string
static void trim_string(char *str) {
    if (str == NULL || strlen(str) == 0) return;
    int inicio = 0;
    while (isspace((unsigned char)str[inicio])) inicio++;

    int fim = strlen(str) - 1;
    while (fim >= inicio && isspace((unsigned char)str[fim])) fim--;

    int i;
    for (i = 0; i <= (fim - inicio); i++) {
        str[i] = str[inicio + i];
    }
    str[i] = '\0';
}

int parse_comando_sql(const char *linha_sql, Comando *cmd_out) {
    if (linha_sql == NULL || cmd_out == NULL) return 0;

    // Inicializa comando limpo
    memset(cmd_out, 0, sizeof(Comando));
    strncpy(cmd_out->sql_original, linha_sql, sizeof(cmd_out->sql_original) - 1);

    char copia;
    strncpy(copia, linha_sql, sizeof(copia) - 1);
    copia[sizeof(copia) - 1] = '\0';
    trim_string(copia);

    // Ignora comentários ou linhas vazias
    if (strlen(copia) == 0 || copia == '-' || copia == '#') {
        return 0;
    }

    // 1. Parser: INSERT INTO
    if (strncasecmp(copia, "INSERT INTO", 11) == 0) {
        cmd_out->op = OP_INSERT;

        if (strstr(copia, "pessoa") != NULL || strstr(copia, "PESSOA") != NULL) {
            cmd_out->entidade = ENT_PESSOA;
            // Exemplo: INSERT INTO pessoa (codigo, nome, fone, data_nascimento, endereco) VALUES (1, 'Ana', '123', '01/01/2000', 'Rua 1')
            char *v = strstr(copia, "VALUES");
            if (v != NULL) {
                sscanf(v, "VALUES (%d, '%99[^']', '%99[^']', '%10[^']', '%99[^']')",
                       &cmd_out->codigo, cmd_out->nome, cmd_out->fone,
                       cmd_out->data_nascimento, cmd_out->endereco);
            }
        } else if (strstr(copia, "tipo_pet") != NULL || strstr(copia, "TIPO_PET") != NULL) {
            cmd_out->entidade = ENT_TIPO_PET;
            char *v = strstr(copia, "VALUES");
            if (v != NULL) {
                sscanf(v, "VALUES (%d, '%99[^']')", &cmd_out->codigo, cmd_out->descricao);
            }
        } else if (strstr(copia, "pet") != NULL || strstr(copia, "PET") != NULL) {
            cmd_out->entidade = ENT_PET;
            char *v = strstr(copia, "VALUES");
            if (v != NULL) {
                sscanf(v, "VALUES (%d, %d, '%99[^']', %d)",
                       &cmd_out->codigo, &cmd_out->codigo_pes, cmd_out->nome, &cmd_out->codigo_tipo_pet);
            }
        }
        return (cmd_out->entidade != ENT_DESCONHECIDA);
    }

    // 2. Parser: SELECT
    if (strncasecmp(copia, "SELECT", 6) == 0) {
        cmd_out->op = OP_SELECT;

        if (strstr(copia, "ORDER BY nome") != NULL || strstr(copia, "ORDER BY descricao") != NULL ||
            strstr(copia, "order by nome") != NULL || strstr(copia, "order by descricao") != NULL) {
            cmd_out->order_by_nome = 1;
        }

        if (strstr(copia, "pessoa") != NULL || strstr(copia, "PESSOA") != NULL) {
            cmd_out->entidade = ENT_PESSOA;
        } else if (strstr(copia, "tipo_pet") != NULL || strstr(copia, "TIPO_PET") != NULL) {
            cmd_out->entidade = ENT_TIPO_PET;
        } else if (strstr(copia, "pet") != NULL || strstr(copia, "PET") != NULL) {
            cmd_out->entidade = ENT_PET;
        }
        return (cmd_out->entidade != ENT_DESCONHECIDA);
    }

    // 3. Parser: DELETE FROM
    if (strncasecmp(copia, "DELETE FROM", 11) == 0) {
        cmd_out->op = OP_DELETE;

        if (strstr(copia, "pessoa") != NULL || strstr(copia, "PESSOA") != NULL) {
            cmd_out->entidade = ENT_PESSOA;
        } else if (strstr(copia, "tipo_pet") != NULL || strstr(copia, "TIPO_PET") != NULL) {
            cmd_out->entidade = ENT_TIPO_PET;
        } else if (strstr(copia, "pet") != NULL || strstr(copia, "PET") != NULL) {
            cmd_out->entidade = ENT_PET;
        }

        char *w = strstr(copia, "WHERE codigo =");
        if (w == NULL) w = strstr(copia, "where codigo =");
        if (w != NULL) {
            sscanf(w, "WHERE codigo = %d", &cmd_out->codigo);
        }
        return (cmd_out->entidade != ENT_DESCONHECIDA);
    }

    // 4. Parser: UPDATE
    if (strncasecmp(copia, "UPDATE", 6) == 0) {
        cmd_out->op = OP_UPDATE;
        if (strstr(copia, "pessoa") != NULL || strstr(copia, "PESSOA") != NULL) {
            cmd_out->entidade = ENT_PESSOA;
        } else if (strstr(copia, "tipo_pet") != NULL || strstr(copia, "TIPO_PET") != NULL) {
            cmd_out->entidade = ENT_TIPO_PET;
        } else if (strstr(copia, "pet") != NULL || strstr(copia, "PET") != NULL) {
            cmd_out->entidade = ENT_PET;
        }

        char *w = strstr(copia, "WHERE codigo =");
        if (w == NULL) w = strstr(copia, "where codigo =");
        if (w != NULL) {
            sscanf(w, "WHERE codigo = %d", &cmd_out->codigo);
        }
        return (cmd_out->entidade != ENT_DESCONHECIDA);
    }

    return 0; // Sintaxe não reconhecida
}

// -------------------------------------------------------------
// Leitura de Arquivo .SQL e Triagem para Filas Específicas
// -------------------------------------------------------------

int ler_script_arquivo(const char *filepath, FilaComando *fila_geral) {
    FILE *arq = fopen(filepath, "r");
    if (arq == NULL) {
        printf("Aviso: Nao foi possivel abrir o arquivo de script '%s'.\n", filepath);
        return 0;
    }

    char linha;
    Comando cmd;
    int contador = 0;

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        if (parse_comando_sql(linha, &cmd)) {
            enfileirar(fila_geral, cmd);
            contador++;
        }
    }

    fclose(arq);
    printf("Script lido com sucesso: %d comandos enfileirados na Fila Geral.\n", contador);
    return 1;
}

void triar_fila_geral(FilaComando *geral, FilaComando *f_pessoa, FilaComando *f_tipo_pet, FilaComando *f_pet) {
    Comando cmd;
    while (desenfileirar(geral, &cmd)) {
        switch (cmd.entidade) {
            case ENT_PESSOA:
                enfileirar(f_pessoa, cmd);
                break;
            case ENT_TIPO_PET:
                enfileirar(f_tipo_pet, cmd);
                break;
            case ENT_PET:
                enfileirar(f_pet, cmd);
                break;
            default:
                break;
        }
    }
}

// -------------------------------------------------------------
// Execução das Filas Específicas sobre as Estruturas
// -------------------------------------------------------------

void executar_fila_especifica(FilaComando *f_especifica, NoPessoa **head_pessoa, NoTipoPet **head_tipo, NoPet **head_pet) {
    Comando cmd;
    while (desenfileirar(f_especifica, &cmd)) {
        printf("\n[EXEC]; SQL: %s\n", cmd.sql_original);

        switch (cmd.entidade) {
            case ENT_PESSOA:
                if (cmd.op == OP_INSERT) {
                    Pessoa p;
                    p.codigo = cmd.codigo;
                    strcpy(p.nome, cmd.nome);
                    strcpy(p.fone, cmd.fone);
                    strcpy(p.data_nascimento, cmd.data_nascimento);
                    strcpy(p.endereco, cmd.endereco);
                    inserir_pessoa(head_pessoa, p);
                } else if (cmd.op == OP_DELETE) {
                    remover_pessoa(head_pessoa, cmd.codigo, *head_pet);
                } else if (cmd.op == OP_SELECT) {
                    if (cmd.order_by_nome) {
                        exibir_pessoas_ordenado(*head_pessoa); // Executa via BST!
                    } else {
                        exibir_pessoas(*head_pessoa); // Exibe direto da lista duplamente encadeada
                    }
                }
                break;

            case ENT_TIPO_PET:
                if (cmd.op == OP_INSERT) {
                    TipoPet tp;
                    tp.codigo = cmd.codigo;
                    strcpy(tp.descricao, cmd.descricao);
                    inserir_tipo_pet(head_tipo, tp);
                } else if (cmd.op == OP_DELETE) {
                    remover_tipo_pet(head_tipo, cmd.codigo, *head_pet);
                } else if (cmd.op == OP_SELECT) {
                    if (cmd.order_by_nome) {
                        exibir_tipos_pet_ordenado(*head_tipo); // Executa via BST!
                    } else {
                        exibir_tipos_pet(*head_tipo);
                    }
                }
                break;

            case ENT_PET:
                if (cmd.op == OP_INSERT) {
                    Pet pt;
                    pt.codigo = cmd.codigo;
                    pt.codigo_pes = cmd.codigo_pes;
                    strcpy(pt.nome, cmd.nome);
                    pt.codigo_tipo_pet = cmd.codigo_tipo_pet;
                    inserir_pet(head_pet, pt, *head_pessoa, *head_tipo);
                } else if (cmd.op == OP_DELETE) {
                    remover_pet(head_pet, cmd.codigo);
                } else if (cmd.op == OP_SELECT) {
                    if (cmd.order_by_nome) {
                        exibir_pets_ordenado(*head_pet); // Executa via BST!
                    } else {
                        exibir_pets(*head_pet);
                    }
                }
                break;

            default:
                break;
        }
    }
}