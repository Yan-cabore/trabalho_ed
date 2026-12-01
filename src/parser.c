#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "parser.h"

#define MAX_COLUNAS_COMANDO 8
#define TAM_NOME_COLUNA 32

/*
 * Cursor percorre a linha sem criar cópias de cada token.
 * O parser consome palavra por palavra e só preenche Comando ao reconhecer
 * uma das formas SQL-like aceitas pelo trabalho.
 */
typedef struct {
    const char *posicao;
} CursorSql;

typedef struct {
    int eh_texto;
    int inteiro;
    char texto[MAX_STRING];
} ValorSql;

enum {
    CAMPO_CODIGO = 1u << 0,
    CAMPO_NOME = 1u << 1,
    CAMPO_FONE = 1u << 2,
    CAMPO_DATA = 1u << 3,
    CAMPO_ENDERECO = 1u << 4,
    CAMPO_DESCRICAO = 1u << 5,
    CAMPO_CODIGO_PESSOA = 1u << 6,
    CAMPO_CODIGO_TIPO = 1u << 7
};

static void pular_espacos(CursorSql *cursor) {
    while (isspace((unsigned char)*cursor->posicao)) {
        cursor->posicao++;
    }
}

/*
 * Consome uma palavra reservada sem diferenciar maiúsculas de minúsculas.
 * A fronteira impede, por exemplo, aceitar INSERTION como INSERT.
 */
static int consumir_palavra(CursorSql *cursor, const char *palavra) {
    size_t tamanho = strlen(palavra);
    char seguinte;

    pular_espacos(cursor);
    if (strncasecmp(cursor->posicao, palavra, tamanho) != 0) {
        return 0;
    }

    seguinte = cursor->posicao[tamanho];
    if (isalnum((unsigned char)seguinte) || seguinte == '_') {
        return 0;
    }

    cursor->posicao += tamanho;
    return 1;
}

static int consumir_simbolo(CursorSql *cursor, char simbolo) {
    pular_espacos(cursor);
    if (*cursor->posicao != simbolo) {
        return 0;
    }
    cursor->posicao++;
    return 1;
}

static int ler_identificador(
    CursorSql *cursor,
    char *destino,
    size_t capacidade
) {
    size_t tamanho = 0;

    pular_espacos(cursor);
    if (!isalpha((unsigned char)*cursor->posicao) && *cursor->posicao != '_') {
        return 0;
    }

    while (isalnum((unsigned char)*cursor->posicao) || *cursor->posicao == '_') {
        if (tamanho + 1 >= capacidade) {
            return 0;
        }
        destino[tamanho++] = *cursor->posicao++;
    }
    destino[tamanho] = '\0';
    return 1;
}

static int ler_inteiro(CursorSql *cursor, int *destino) {
    char *fim;
    long valor;

    pular_espacos(cursor);
    errno = 0;
    valor = strtol(cursor->posicao, &fim, 10);
    if (fim == cursor->posicao || errno == ERANGE ||
        valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }

    *destino = (int)valor;
    cursor->posicao = fim;
    return 1;
}

/* Lê texto entre aspas simples; '' dentro do valor representa uma aspa. */
static int ler_texto_entre_aspas(
    CursorSql *cursor,
    char *destino,
    size_t capacidade
) {
    size_t tamanho = 0;

    pular_espacos(cursor);
    if (*cursor->posicao != '\'') {
        return 0;
    }
    cursor->posicao++;

    while (*cursor->posicao != '\0') {
        if (*cursor->posicao == '\'') {
            if (cursor->posicao[1] == '\'') {
                if (tamanho + 1 >= capacidade) {
                    return 0;
                }
                destino[tamanho++] = '\'';
                cursor->posicao += 2;
                continue;
            }

            cursor->posicao++;
            destino[tamanho] = '\0';
            return 1;
        }

        if (tamanho + 1 >= capacidade) {
            return 0;
        }
        destino[tamanho++] = *cursor->posicao++;
    }

    return 0;
}

/* Lê um número ou texto entre aspas, preservando espaços e vírgulas do texto. */
static int ler_valor(CursorSql *cursor, ValorSql *valor) {
    memset(valor, 0, sizeof(*valor));
    pular_espacos(cursor);

    if (*cursor->posicao == '\'') {
        valor->eh_texto = 1;
        return ler_texto_entre_aspas(
            cursor, valor->texto, sizeof(valor->texto));
    }

    return ler_inteiro(cursor, &valor->inteiro);
}

static EntidadeAlvo identificar_entidade(const char *nome) {
    if (strcasecmp(nome, "pessoa") == 0) {
        return ENT_PESSOA;
    }
    if (strcasecmp(nome, "tipo_pet") == 0) {
        return ENT_TIPO_PET;
    }
    if (strcasecmp(nome, "pet") == 0) {
        return ENT_PET;
    }
    return ENT_DESCONHECIDA;
}

static int ler_lista_colunas(
    CursorSql *cursor,
    char colunas[][TAM_NOME_COLUNA],
    size_t capacidade,
    size_t *quantidade
) {
    /* Guarda os nomes para associar cada valor à coluna correta. */
    *quantidade = 0;
    if (!consumir_simbolo(cursor, '(')) {
        return 0;
    }

    do {
        if (*quantidade >= capacidade ||
            !ler_identificador(cursor, colunas[*quantidade],
                               TAM_NOME_COLUNA)) {
            return 0;
        }
        (*quantidade)++;
    } while (consumir_simbolo(cursor, ','));

    return consumir_simbolo(cursor, ')');
}

static int ler_lista_valores(
    CursorSql *cursor,
    ValorSql valores[],
    size_t capacidade,
    size_t *quantidade
) {
    /* Valores ficam separados da lista de colunas até a etapa de mapeamento. */
    *quantidade = 0;
    if (!consumir_simbolo(cursor, '(')) {
        return 0;
    }

    do {
        if (*quantidade >= capacidade ||
            !ler_valor(cursor, &valores[*quantidade])) {
            return 0;
        }
        (*quantidade)++;
    } while (consumir_simbolo(cursor, ','));

    return consumir_simbolo(cursor, ')');
}

static int fim_da_instrucao(CursorSql *cursor) {
    pular_espacos(cursor);
    if (*cursor->posicao == ';') {
        cursor->posicao++;
        pular_espacos(cursor);
    }
    return *cursor->posicao == '\0';
}

static int atribuir_insercao(
    Comando *comando,
    const char *coluna,
    const ValorSql *valor,
    unsigned int *campos_preenchidos
) {
    /* Traduz o nome da coluna para o campo correspondente de Comando. */
    unsigned int campo;

    if (strcasecmp(coluna, "codigo") == 0) {
        campo = CAMPO_CODIGO;
        if (valor->eh_texto) return 0;
        comando->codigo = valor->inteiro;
    } else if (comando->entidade == ENT_TIPO_PET &&
               strcasecmp(coluna, "nome") == 0) {
        campo = CAMPO_DESCRICAO;
        if (!valor->eh_texto) return 0;
        snprintf(comando->descricao, sizeof(comando->descricao), "%s",
                 valor->texto);
        comando->has_descricao = 1;
    } else if (strcasecmp(coluna, "nome") == 0) {
        campo = CAMPO_NOME;
        if (!valor->eh_texto) return 0;
        snprintf(comando->nome, sizeof(comando->nome), "%s", valor->texto);
        comando->has_nome = 1;
    } else if (strcasecmp(coluna, "fone") == 0) {
        campo = CAMPO_FONE;
        if (!valor->eh_texto) return 0;
        snprintf(comando->fone, sizeof(comando->fone), "%s", valor->texto);
        comando->has_fone = 1;
    } else if (strcasecmp(coluna, "data_nascimento") == 0) {
        campo = CAMPO_DATA;
        if (!valor->eh_texto || valor->texto[0] == '\0' ||
            strlen(valor->texto) >= sizeof(comando->data_nascimento)) {
            return 0;
        }
        memcpy(comando->data_nascimento, valor->texto,
               strlen(valor->texto) + 1);
        comando->has_data_nascimento = 1;
    } else if (strcasecmp(coluna, "endereco") == 0) {
        campo = CAMPO_ENDERECO;
        if (!valor->eh_texto) return 0;
        snprintf(comando->endereco, sizeof(comando->endereco), "%s",
                 valor->texto);
        comando->has_endereco = 1;
    } else if (strcasecmp(coluna, "descricao") == 0) {
        campo = CAMPO_DESCRICAO;
        if (!valor->eh_texto) return 0;
        snprintf(comando->descricao, sizeof(comando->descricao), "%s",
                 valor->texto);
        comando->has_descricao = 1;
    } else if (strcasecmp(coluna, "codigo_pes") == 0 ||
               strcasecmp(coluna, "codigo_cli") == 0 ||
               strcasecmp(coluna, "codigo_pet") == 0) {
        campo = CAMPO_CODIGO_PESSOA;
        if (valor->eh_texto) return 0;
        comando->codigo_pes = valor->inteiro;
        comando->has_codigo_pes = 1;
    } else if (strcasecmp(coluna, "codigo_tipo_pet") == 0 ||
               strcasecmp(coluna, "codigo_tipo") == 0) {
        campo = CAMPO_CODIGO_TIPO;
        if (valor->eh_texto) return 0;
        comando->codigo_tipo_pet = valor->inteiro;
        comando->has_codigo_tipo_pet = 1;
    } else {
        return 0;
    }

    if ((*campos_preenchidos & campo) != 0) {
        return 0;
    }
    *campos_preenchidos |= campo;
    return 1;
}

static int campo_de_atualizacao(
    Comando *comando,
    const char *coluna,
    const ValorSql *valor
) {
    /* Campos não informados continuam com has_* falso e não serão alterados. */
    if (comando->entidade == ENT_PESSOA) {
        if (strcasecmp(coluna, "nome") == 0 && valor->eh_texto &&
            valor->texto[0] != '\0') {
            if (comando->has_nome) return 0;
            snprintf(comando->nome, sizeof(comando->nome), "%s", valor->texto);
            comando->has_nome = 1;
        } else if (strcasecmp(coluna, "fone") == 0 && valor->eh_texto) {
            if (comando->has_fone) return 0;
            snprintf(comando->fone, sizeof(comando->fone), "%s", valor->texto);
            comando->has_fone = 1;
        } else if (strcasecmp(coluna, "data_nascimento") == 0 &&
                   valor->eh_texto && valor->texto[0] != '\0' &&
                   strlen(valor->texto) <
                       sizeof(comando->data_nascimento)) {
            if (comando->has_data_nascimento) return 0;
            memcpy(comando->data_nascimento, valor->texto,
                   strlen(valor->texto) + 1);
            comando->has_data_nascimento = 1;
        } else if (strcasecmp(coluna, "endereco") == 0 && valor->eh_texto) {
            if (comando->has_endereco) return 0;
            snprintf(comando->endereco, sizeof(comando->endereco), "%s",
                     valor->texto);
            comando->has_endereco = 1;
        } else {
            return 0;
        }
        return 1;
    }

    if (comando->entidade == ENT_TIPO_PET) {
        if ((strcasecmp(coluna, "descricao") == 0 ||
             strcasecmp(coluna, "nome") == 0) && valor->eh_texto &&
            valor->texto[0] != '\0') {
            if (comando->has_descricao) return 0;
            snprintf(comando->descricao, sizeof(comando->descricao), "%s",
                     valor->texto);
            comando->has_descricao = 1;
            return 1;
        }
        return 0;
    }

    if (comando->entidade == ENT_PET) {
        if (strcasecmp(coluna, "nome") == 0 && valor->eh_texto &&
            valor->texto[0] != '\0') {
            if (comando->has_nome) return 0;
            snprintf(comando->nome, sizeof(comando->nome), "%s", valor->texto);
            comando->has_nome = 1;
        } else if ((strcasecmp(coluna, "codigo_pes") == 0 ||
                    strcasecmp(coluna, "codigo_cli") == 0 ||
                    strcasecmp(coluna, "codigo_pet") == 0) &&
                   !valor->eh_texto) {
            if (comando->has_codigo_pes) return 0;
            comando->codigo_pes = valor->inteiro;
            comando->has_codigo_pes = 1;
        } else if ((strcasecmp(coluna, "codigo_tipo_pet") == 0 ||
                    strcasecmp(coluna, "codigo_tipo") == 0) &&
                   !valor->eh_texto) {
            if (comando->has_codigo_tipo_pet) return 0;
            comando->codigo_tipo_pet = valor->inteiro;
            comando->has_codigo_tipo_pet = 1;
        } else {
            return 0;
        }
        return 1;
    }

    return 0;
}

static int parse_insert(CursorSql *cursor, Comando *comando) {
    char tabela[TAM_NOME_COLUNA];
    char colunas[MAX_COLUNAS_COMANDO][TAM_NOME_COLUNA];
    ValorSql valores[MAX_COLUNAS_COMANDO];
    size_t quantidade_colunas;
    size_t quantidade_valores;
    unsigned int campos = 0;

    if (!consumir_palavra(cursor, "INSERT") ||
        !consumir_palavra(cursor, "INTO") ||
        !ler_identificador(cursor, tabela, sizeof(tabela))) {
        return 0;
    }
    comando->entidade = identificar_entidade(tabela);
    if (comando->entidade == ENT_DESCONHECIDA ||
        !ler_lista_colunas(cursor, colunas, MAX_COLUNAS_COMANDO,
                           &quantidade_colunas) ||
        !consumir_palavra(cursor, "VALUES") ||
        !ler_lista_valores(cursor, valores, MAX_COLUNAS_COMANDO,
                           &quantidade_valores) ||
        quantidade_colunas != quantidade_valores ||
        !fim_da_instrucao(cursor)) {
        return 0;
    }

    /* A associação é pelo nome da coluna, portanto a ordem pode variar. */
    for (size_t i = 0; i < quantidade_colunas; i++) {
        if (!atribuir_insercao(comando, colunas[i], &valores[i], &campos)) {
            return 0;
        }
    }

    switch (comando->entidade) {
        case ENT_PESSOA:
            return (campos & (CAMPO_CODIGO | CAMPO_NOME | CAMPO_DATA)) ==
                   (CAMPO_CODIGO | CAMPO_NOME | CAMPO_DATA);
        case ENT_TIPO_PET:
            return (campos & (CAMPO_CODIGO | CAMPO_DESCRICAO)) ==
                   (CAMPO_CODIGO | CAMPO_DESCRICAO);
        case ENT_PET:
            return (campos & (CAMPO_CODIGO | CAMPO_CODIGO_PESSOA |
                              CAMPO_NOME | CAMPO_CODIGO_TIPO)) ==
                   (CAMPO_CODIGO | CAMPO_CODIGO_PESSOA |
                    CAMPO_NOME | CAMPO_CODIGO_TIPO);
        default:
            return 0;
    }
}

/* Lê o campo e o valor após o token WHERE já ter sido consumido. */
static int ler_filtro_codigo(CursorSql *cursor, Comando *comando) {
    char campo[TAM_NOME_COLUNA];

    if (!ler_identificador(cursor, campo, sizeof(campo)) ||
        strcasecmp(campo, "codigo") != 0 ||
        !consumir_simbolo(cursor, '=') ||
        !ler_inteiro(cursor, &comando->codigo_filtro)) {
        return 0;
    }

    comando->tem_filtro_codigo = 1;
    return 1;
}

static int parse_select(CursorSql *cursor, Comando *comando) {
    char tabela[TAM_NOME_COLUNA];
    char campo[TAM_NOME_COLUNA];

    if (!consumir_palavra(cursor, "SELECT") ||
        !consumir_simbolo(cursor, '*') ||
        !consumir_palavra(cursor, "FROM") ||
        !ler_identificador(cursor, tabela, sizeof(tabela))) {
        return 0;
    }

    comando->entidade = identificar_entidade(tabela);
    if (comando->entidade == ENT_DESCONHECIDA) {
        return 0;
    }

    /* Primeiro aplica o filtro; depois, opcionalmente, registra a ordenação. */
    if (consumir_palavra(cursor, "WHERE") &&
        !ler_filtro_codigo(cursor, comando)) {
        return 0;
    }

    if (consumir_palavra(cursor, "ORDER")) {
        if (!consumir_palavra(cursor, "BY") ||
            !ler_identificador(cursor, campo, sizeof(campo))) {
            return 0;
        }

        if (strcasecmp(campo, "nome") == 0) {
            comando->ordenacao = ORDENACAO_NOME;
        } else if (strcasecmp(campo, "descricao") == 0 &&
                   comando->entidade == ENT_TIPO_PET) {
            comando->ordenacao = ORDENACAO_DESCRICAO;
        } else {
            return 0;
        }
    }

    return fim_da_instrucao(cursor);
}

static int parse_delete(CursorSql *cursor, Comando *comando) {
    char tabela[TAM_NOME_COLUNA];

    if (!consumir_palavra(cursor, "DELETE") ||
        !consumir_palavra(cursor, "FROM") ||
        !ler_identificador(cursor, tabela, sizeof(tabela))) {
        return 0;
    }
    comando->entidade = identificar_entidade(tabela);
    return comando->entidade != ENT_DESCONHECIDA &&
           consumir_palavra(cursor, "WHERE") &&
           ler_identificador(cursor, tabela, sizeof(tabela)) &&
           strcasecmp(tabela, "codigo") == 0 &&
           consumir_simbolo(cursor, '=') &&
           ler_inteiro(cursor, &comando->codigo) &&
           fim_da_instrucao(cursor);
}

static int parse_update(CursorSql *cursor, Comando *comando) {
    char tabela[TAM_NOME_COLUNA];
    char coluna[TAM_NOME_COLUNA];
    ValorSql valor;
    int encontrou_atualizacao = 0;

    if (!consumir_palavra(cursor, "UPDATE") ||
        !ler_identificador(cursor, tabela, sizeof(tabela))) {
        return 0;
    }
    comando->entidade = identificar_entidade(tabela);

    if (comando->entidade == ENT_DESCONHECIDA ||
        !consumir_palavra(cursor, "SET")) {
        return 0;
    }

    do {
        if (!ler_identificador(cursor, coluna, sizeof(coluna)) ||
            !consumir_simbolo(cursor, '=') ||
            !ler_valor(cursor, &valor) ||
            !campo_de_atualizacao(comando, coluna, &valor)) {
            return 0;
        }
        encontrou_atualizacao = 1;
    } while (consumir_simbolo(cursor, ','));

    return encontrou_atualizacao &&
           consumir_palavra(cursor, "WHERE") &&
           ler_identificador(cursor, coluna, sizeof(coluna)) &&
           strcasecmp(coluna, "codigo") == 0 &&
           consumir_simbolo(cursor, '=') &&
           ler_inteiro(cursor, &comando->codigo) &&
           fim_da_instrucao(cursor);
}

static int linha_ignorada(const char *linha) {
    CursorSql cursor = {linha};

    pular_espacos(&cursor);
    return *cursor.posicao == '\0' ||
           strncmp(cursor.posicao, "--", 2) == 0 ||
           *cursor.posicao == '#';
}

int parse_comando_sql(const char *linha_sql, Comando *comando_saida) {
    char sql[MAX_SQL];
    CursorSql cursor;
    int valido = 0;

    if (linha_sql == NULL || comando_saida == NULL) {
        return 0;
    }

    /* Evita que valores de um comando anterior contaminem este resultado. */
    memset(comando_saida, 0, sizeof(*comando_saida));
    snprintf(comando_saida->sql_original,
             sizeof(comando_saida->sql_original), "%s", linha_sql);
    snprintf(sql, sizeof(sql), "%s", linha_sql);
    cursor.posicao = sql;

    if (linha_ignorada(sql)) {
        return 0;
    }

    pular_espacos(&cursor);
    if (strncasecmp(cursor.posicao, "INSERT", 6) == 0) {
        comando_saida->op = OP_INSERT;
        valido = parse_insert(&cursor, comando_saida);
    } else if (strncasecmp(cursor.posicao, "SELECT", 6) == 0) {
        comando_saida->op = OP_SELECT;
        valido = parse_select(&cursor, comando_saida);
    } else if (strncasecmp(cursor.posicao, "DELETE", 6) == 0) {
        comando_saida->op = OP_DELETE;
        valido = parse_delete(&cursor, comando_saida);
    } else if (strncasecmp(cursor.posicao, "UPDATE", 6) == 0) {
        comando_saida->op = OP_UPDATE;
        valido = parse_update(&cursor, comando_saida);
    }

    return valido;
}

int ler_script_arquivo(const char *caminho, FilaComando *fila_geral) {
    FILE *arquivo;
    char linha[MAX_SQL];
    Comando comando;
    unsigned long ordem = 0;
    unsigned long numero_linha = 0;
    int quantidade = 0;

    if (caminho == NULL || fila_geral == NULL) {
        return 0;
    }

    arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        fprintf(stderr, "Aviso: nao foi possivel abrir o script '%s'.\n", caminho);
        return 0;
    }

    /* Cada instrução ocupa uma linha; comandos inválidos são reportados e pulados. */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        numero_linha++;
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            int caractere = fgetc(arquivo);
            if (caractere != '\n' && caractere != EOF) {
                while (caractere != '\n' && caractere != EOF) {
                    caractere = fgetc(arquivo);
                }
                fprintf(stderr, "Linha %lu: comando excede o limite de %d bytes.\n",
                        numero_linha, MAX_SQL - 1);
                continue;
            }
        }

        if (linha_ignorada(linha)) {
            continue;
        }
        if (!parse_comando_sql(linha, &comando)) {
            fprintf(stderr, "Linha %lu: comando invalido ou nao suportado.\n",
                    numero_linha);
            continue;
        }

        comando.ordem_script = ordem++;
        if (!enfileirar(fila_geral, comando)) {
            fclose(arquivo);
            return 0;
        }
        quantidade++;
    }

    if (ferror(arquivo)) {
        fclose(arquivo);
        fprintf(stderr, "Erro ao ler o script '%s'.\n", caminho);
        return 0;
    }

    fclose(arquivo);
    printf("Script lido: %d comandos validos enfileirados.\n", quantidade);
    return 1;
}