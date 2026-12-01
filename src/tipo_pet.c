#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tipo_pet.h"
#include "pet.h"
#include "arvore.h"

static size_t separar_campos(char *linha, char *campos[], size_t capacidade) {
    size_t quantidade = 0;
    linha[strcspn(linha, "\r\n")] = '\0';

    if (capacidade == 0) {
        return 0;
    }
    campos[quantidade++] = linha;

    for (char *cursor_campo = linha; *cursor_campo != '\0'; cursor_campo++) {
        if (*cursor_campo == ';') {
            *cursor_campo = '\0';
            if (quantidade == capacidade) {
                return capacidade + 1;
            }
            campos[quantidade++] = cursor_campo + 1;
        }
    }
    return quantidade;
}

static int converter_inteiro(const char *texto, int *resultado) {
    char *fim;
    long valor;

    errno = 0;
    valor = strtol(texto, &fim, 10);
    if (texto == fim || *fim != '\0' || errno == ERANGE ||
        valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }
    *resultado = (int)valor;
    return 1;
}

static int copiar_campo(char *destino, size_t capacidade, const char *origem) {
    size_t tamanho = strlen(origem);
    if (tamanho >= capacidade) {
        return 0;
    }
    memcpy(destino, origem, tamanho + 1);
    return 1;
}

static void exibir_tipo_pet(const TipoPet *tipo) {
    printf("Codigo: %d | Descricao: %s\n", tipo->codigo, tipo->descricao);
}

/* A lista vazia começa sem nó; o primeiro cadastro define a cabeça. */
NoTipoPet* criar_lista_tipo_pet(void) {
    return NULL;
}

/* Busca linear pelo código do tipo. */
NoTipoPet* buscar_tipo_pet_por_codigo(
    NoTipoPet *cabeca, const IndicesHash *indices, int codigo
) {
    if (indices != NULL && indices->tipos_pet.baldes != NULL) {
        return hash_buscar(&indices->tipos_pet, codigo);
    }

    NoTipoPet *no_atual = cabeca;

    while (no_atual != NULL) {
        if (no_atual->registro.codigo == codigo) {
            return no_atual;
        }

        no_atual = no_atual->prox;
    }

    return NULL;
}

int inserir_tipo_pet(
    NoTipoPet **cabeca,
    IndicesHash *indices,
    TipoPet tipo_pet_registro
) {
    /* Código único e descrição obrigatória são verificados antes da alocação. */
    if (cabeca == NULL || indices == NULL ||
        tipo_pet_registro.descricao[0] == '\0') {
        printf("Erro: descricao do tipo de pet e obrigatoria.\n");
        return 0;
    }

    if (buscar_tipo_pet_por_codigo(
            *cabeca, indices, tipo_pet_registro.codigo) != NULL) {
        printf("Erro: Ja existe um Tipo de Pet cadastrado com o codigo %d.\n", tipo_pet_registro.codigo);
        return 0;
    }

    NoTipoPet *novo_no = (NoTipoPet*) malloc(sizeof(NoTipoPet));

    if (novo_no == NULL) {
        printf("Erro: Falha de alocacao de memoria para TipoPet.\n");
        return 0;
    }

    novo_no->registro = tipo_pet_registro;
    novo_no->prox = NULL;
    novo_no->ant = NULL;

    if (!hash_inserir(&indices->tipos_pet,
                      tipo_pet_registro.codigo, novo_no)) {
        free(novo_no);
        fprintf(stderr, "Erro: nao foi possivel indexar o tipo de pet.\n");
        return 0;
    }

    if (*cabeca == NULL) {
        *cabeca = novo_no;
    } else {
        NoTipoPet *no_atual = *cabeca;

        while (no_atual->prox != NULL) {
            no_atual = no_atual->prox;
        }

        no_atual->prox = novo_no;
        novo_no->ant = no_atual;
    }

    return 1;
}

int atualizar_tipo_pet(
    NoTipoPet *cabeca,
    const IndicesHash *indices,
    TipoPet tipo_pet_registro
) {
    NoTipoPet *no_encontrado =
        buscar_tipo_pet_por_codigo(cabeca, indices, tipo_pet_registro.codigo);

    if (no_encontrado == NULL) {
        printf("Erro: TipoPet com codigo %d nao encontrado.\n", tipo_pet_registro.codigo);
        return 0;
    }

    if (strlen(tipo_pet_registro.descricao) > 0) {
        strcpy(no_encontrado->registro.descricao, tipo_pet_registro.descricao);
    }

    return 1;
}

int possui_pets_com_tipo(NoPet *cabeca_pets, int codigo_tipo_pet) {
    NoPet *no_atual = cabeca_pets;

    while (no_atual != NULL) {
        if (no_atual->registro.codigo_tipo_pet == codigo_tipo_pet) {
            return 1;
        }

        no_atual = no_atual->prox;
    }

    return 0;
}

int remover_tipo_pet(
    NoTipoPet **cabeca,
    IndicesHash *indices,
    int codigo,
    NoPet *cabeca_pets
) {
    if (cabeca == NULL || *cabeca == NULL || indices == NULL) {
        return 0;
    }

    NoTipoPet *no_encontrado =
        buscar_tipo_pet_por_codigo(*cabeca, indices, codigo);

    if (no_encontrado == NULL) {
        printf("Erro: TipoPet com codigo %d nao encontrado.\n", codigo);
        return 0;
    }

    /* Não remove o tipo se algum pet ainda o referencia. */
    if (possui_pets_com_tipo(cabeca_pets, codigo)) {
        printf("Erro de Integridade: Nao e possivel remover o TipoPet (%d) pois existem pet(s) cadastrados com este tipo.\n", codigo);
        return 0;
    }

    if (!hash_remover(&indices->tipos_pet, codigo)) {
        fprintf(stderr, "Erro interno: tipo de pet ausente do indice hash.\n");
        return 0;
    }

    if (no_encontrado->ant != NULL) {
        no_encontrado->ant->prox = no_encontrado->prox;
    } else {
        *cabeca = no_encontrado->prox;
    }

    if (no_encontrado->prox != NULL) {
        no_encontrado->prox->ant = no_encontrado->ant;
    }

    free(no_encontrado);

    return 1;
}

void exibir_tipos_pet(NoTipoPet *cabeca) {
    NoTipoPet *no_atual = cabeca;

    printf("\n--- LISTA DE TIPOS DE PET ---\n");

    if (no_atual == NULL) {
        printf("Nenhum tipo de pet cadastrado.\n");
        return;
    }

    while (no_atual != NULL) {
        exibir_tipo_pet(&no_atual->registro);
        no_atual = no_atual->prox;
    }

    printf("-----------------------------\n\n");
}

void exibir_tipo_pet_por_codigo(
    NoTipoPet *cabeca, const IndicesHash *indices, int codigo
) {
    NoTipoPet *tipo = buscar_tipo_pet_por_codigo(cabeca, indices, codigo);
    if (tipo == NULL) {
        printf("Nenhum tipo de pet encontrado com codigo %d.\n", codigo);
        return;
    }
    exibir_tipo_pet(&tipo->registro);
}

void liberar_lista_tipo_pet(NoTipoPet **cabeca) {
    if (cabeca == NULL) {
        return;
    }

    NoTipoPet *no_atual = *cabeca;

    while (no_atual != NULL) {
        NoTipoPet *no_temporario = no_atual;
        no_atual = no_atual->prox;
        free(no_temporario);
    }

    *cabeca = NULL;
}

int importar_tipos_pet_texto(
    NoTipoPet **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
) {
    if (cabeca == NULL || indices == NULL) {
        return 0;
    }

    errno = 0;
    FILE *arquivo = fopen(caminho_arquivo, "r");

    if (arquivo == NULL) {
        return errno == ENOENT;
    }

    char linha[512];
    unsigned long numero_linha = 0;

    /* A divisão conserva descrições vazias para que sejam rejeitadas claramente. */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *campos[2];
        TipoPet tipo = {0};
        numero_linha++;

        if (separar_campos(linha, campos, 2) != 2 ||
            !converter_inteiro(campos[0], &tipo.codigo) ||
            !copiar_campo(tipo.descricao, sizeof(tipo.descricao), campos[1]) ||
            !inserir_tipo_pet(cabeca, indices, tipo)) {
            fprintf(stderr, "Registro invalido em %s, linha %lu.\n",
                    caminho_arquivo, numero_linha);
        }
    }

    if (ferror(arquivo)) {
        fclose(arquivo);
        return 0;
    }
    fclose(arquivo);

    return 1;
}

ResultadoCargaBinaria carregar_tipos_pet_binario(
    NoTipoPet **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
) {
    FILE *arquivo;
    TipoPet tipo;

    if (cabeca == NULL || indices == NULL) {
        return CARGA_BINARIA_ERRO;
    }

    errno = 0;
    arquivo = fopen(caminho_arquivo, "rb");
    if (arquivo == NULL) {
        return errno == ENOENT ? CARGA_BINARIA_AUSENTE : CARGA_BINARIA_ERRO;
    }

    if (fseek(arquivo, 0, SEEK_END) != 0) {
        fclose(arquivo);
        return CARGA_BINARIA_ERRO;
    }
    long tamanho = ftell(arquivo);
    if (tamanho < 0 || tamanho % (long)sizeof(TipoPet) != 0 ||
        fseek(arquivo, 0, SEEK_SET) != 0) {
        fclose(arquivo);
        return CARGA_BINARIA_ERRO;
    }

    while (fread(&tipo, sizeof(tipo), 1, arquivo) == 1) {
        if (!inserir_tipo_pet(cabeca, indices, tipo)) {
            fprintf(stderr, "Registro de tipo de pet invalido em %s.\n",
                    caminho_arquivo);
        }
    }

    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    return erro_leitura || erro_fechamento != 0
        ? CARGA_BINARIA_ERRO
        : CARGA_BINARIA_OK;
}

int salvar_tipos_pet_binario(NoTipoPet *cabeca, const char *caminho_arquivo) {
    FILE *arquivo = fopen(caminho_arquivo, "wb");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir %s para gravacao binaria.\n",
                caminho_arquivo);
        return 0;
    }

    int sucesso = 1;
    for (NoTipoPet *no_atual = cabeca; no_atual != NULL;
         no_atual = no_atual->prox) {
        if (fwrite(&no_atual->registro, sizeof(TipoPet), 1, arquivo) != 1) {
            sucesso = 0;
            break;
        }
    }

    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }
    return sucesso;
}

void processar_select_tipo_pet_order_by_descricao(
    NoTipoPet *cabeca_tipos_pet,
    int filtrar_por_codigo,
    int codigo
) {
    NoArvore *raiz = NULL;
    NoTipoPet *no_atual = cabeca_tipos_pet;

    /* Só os tipos que passam pelo WHERE entram na árvore de ordenação. */
    while (no_atual != NULL) {
        if (!filtrar_por_codigo || no_atual->registro.codigo == codigo) {
            char linha[ARVORE_MAX_LINHA];
            snprintf(linha, sizeof(linha), "Codigo: %d | Descricao: %s",
                     no_atual->registro.codigo, no_atual->registro.descricao);
            raiz = inserir_arvore(raiz, no_atual->registro.descricao, linha);
        }
        no_atual = no_atual->prox;
    }

    printf("\n--- TIPOS DE PET ORDENADOS POR DESCRIÇÃO (ÁRVORE BINÁRIA) ---\n");
    if (raiz == NULL) {
        printf("Nenhum tipo de pet encontrado para a consulta.\n");
    } else {
        exibir_arvore_em_ordem(raiz);
    }
    printf("--------------------------------------------------------------\n");

    liberar_arvore(raiz);
}
