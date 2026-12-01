#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static void exibir_pet(const Pet *pet) {
    printf("Codigo: %d | Codigo Dono: %d | Nome: %s | Codigo Tipo: %d\n",
           pet->codigo, pet->codigo_pes, pet->nome, pet->codigo_tipo_pet);
}

/* A lista vazia é representada por NULL. */
NoPet* criar_lista_pet(void) {
    return NULL;
}

/* Busca linear por código; usada em CRUD e no SELECT filtrado. */
NoPet* buscar_pet_por_codigo(
    NoPet *cabeca, const IndicesHash *indices, int codigo
) {
    if (indices != NULL && indices->pets.baldes != NULL) {
        return hash_buscar(&indices->pets, codigo);
    }

    NoPet *no_atual = cabeca;

    while (no_atual != NULL) {
        if (no_atual->registro.codigo == codigo) {
            return no_atual;
        }

        no_atual = no_atual->prox;
    }

    return NULL;
}

int possui_pets_associados(NoPet *cabeca_pets, int codigo_pes) {
    NoPet *no_atual = cabeca_pets;

    while (no_atual != NULL) {
        if (no_atual->registro.codigo_pes == codigo_pes) {
            return 1;
        }

        no_atual = no_atual->prox;
    }

    return 0;
}

int inserir_pet(
    NoPet **cabeca_pets,
    IndicesHash *indices,
    Pet pet_registro
) {
    /* Confere unicidade e as duas referências antes de criar o nó. */
    if (cabeca_pets == NULL || indices == NULL ||
        pet_registro.nome[0] == '\0') {
        printf("Erro: nome do pet e obrigatorio.\n");
        return 0;
    }

    if (buscar_pet_por_codigo(
            *cabeca_pets, indices, pet_registro.codigo) != NULL) {
        printf("Erro: Ja existe um Pet cadastrado com o codigo %d.\n", pet_registro.codigo);
        return 0;
    }

    if (hash_buscar(&indices->pessoas, pet_registro.codigo_pes) == NULL) {
        printf("Erro de Integridade: Pessoa com codigo %d nao existe.\n", pet_registro.codigo_pes);
        return 0;
    }

    if (hash_buscar(&indices->tipos_pet,
                    pet_registro.codigo_tipo_pet) == NULL) {
        printf("Erro de Integridade: TipoPet com codigo %d nao existe.\n", pet_registro.codigo_tipo_pet);
        return 0;
    }

    NoPet *novo_no = (NoPet*) malloc(sizeof(NoPet));

    if (novo_no == NULL) {
        printf("Erro: Falha de alocacao de memoria para Pet.\n");
        return 0;
    }

    novo_no->registro = pet_registro;
    novo_no->prox = NULL;
    novo_no->ant = NULL;

    if (!hash_inserir(&indices->pets, pet_registro.codigo, novo_no)) {
        free(novo_no);
        fprintf(stderr, "Erro: nao foi possivel indexar o pet.\n");
        return 0;
    }

    if (*cabeca_pets == NULL) {
        *cabeca_pets = novo_no;
    } else {
        NoPet *no_atual = *cabeca_pets;

        while (no_atual->prox != NULL) {
            no_atual = no_atual->prox;
        }

        no_atual->prox = novo_no;
        novo_no->ant = no_atual;
    }

    return 1;
}

int atualizar_pet(
    NoPet *cabeca_pets,
    const IndicesHash *indices,
    Pet pet_registro,
    int alterar_nome,
    int alterar_codigo_pes,
    int alterar_codigo_tipo
) {
    if (indices == NULL) {
        return 0;
    }

    NoPet *no_encontrado =
        buscar_pet_por_codigo(cabeca_pets, indices, pet_registro.codigo);

    if (no_encontrado == NULL) {
        printf("Erro: Pet com codigo %d nao encontrado.\n", pet_registro.codigo);
        return 0;
    }

    /* Todas as referências novas são validadas antes de alterar o registro. */
    if (alterar_nome && pet_registro.nome[0] == '\0') {
        printf("Erro: o nome do pet nao pode ficar vazio.\n");
        return 0;
    }

    if (alterar_codigo_pes &&
        hash_buscar(&indices->pessoas, pet_registro.codigo_pes) == NULL) {
        printf("Erro de Integridade: Pessoa com codigo %d nao existe.\n",
               pet_registro.codigo_pes);
        return 0;
    }

    if (alterar_codigo_tipo &&
        hash_buscar(&indices->tipos_pet,
                    pet_registro.codigo_tipo_pet) == NULL) {
        printf("Erro de Integridade: TipoPet com codigo %d nao existe.\n",
               pet_registro.codigo_tipo_pet);
        return 0;
    }

    if (alterar_codigo_pes) {
        no_encontrado->registro.codigo_pes = pet_registro.codigo_pes;
    }

    if (alterar_codigo_tipo) {
        no_encontrado->registro.codigo_tipo_pet = pet_registro.codigo_tipo_pet;
    }

    if (alterar_nome) {
        strcpy(no_encontrado->registro.nome, pet_registro.nome);
    }

    return 1;
}

int remover_pet(NoPet **cabeca, IndicesHash *indices, int codigo) {
    if (cabeca == NULL || *cabeca == NULL || indices == NULL) {
        return 0;
    }

    NoPet *no_encontrado = buscar_pet_por_codigo(*cabeca, indices, codigo);

    if (no_encontrado == NULL) {
        printf("Erro: Pet com codigo %d nao encontrado.\n", codigo);
        return 0;
    }

    if (!hash_remover(&indices->pets, codigo)) {
        fprintf(stderr, "Erro interno: pet ausente do indice hash.\n");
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

void exibir_pets(NoPet *cabeca) {
    NoPet *no_atual = cabeca;

    printf("\n--- LISTA DE PETS ---\n");

    if (no_atual == NULL) {
        printf("Nenhum pet cadastrado.\n");
        return;
    }

    while (no_atual != NULL) {
        exibir_pet(&no_atual->registro);
        no_atual = no_atual->prox;
    }

    printf("---------------------\n\n");
}

void exibir_pet_por_codigo(
    NoPet *cabeca, const IndicesHash *indices, int codigo
) {
    NoPet *pet = buscar_pet_por_codigo(cabeca, indices, codigo);
    if (pet == NULL) {
        printf("Nenhum pet encontrado com codigo %d.\n", codigo);
        return;
    }
    exibir_pet(&pet->registro);
}

void liberar_lista_pet(NoPet **cabeca) {
    if (cabeca == NULL) {
        return;
    }

    NoPet *no_atual = *cabeca;

    while (no_atual != NULL) {
        NoPet *no_temporario = no_atual;
        no_atual = no_atual->prox;
        free(no_temporario);
    }

    *cabeca = NULL;
}

int importar_pets_texto(
    NoPet **cabeca,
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

    /* O carregamento usa inserir_pet para reaplicar unicidade e integridade. */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *campos[4];
        Pet pet = {0};
        numero_linha++;

        if (separar_campos(linha, campos, 4) != 4 ||
            !converter_inteiro(campos[0], &pet.codigo) ||
            !converter_inteiro(campos[1], &pet.codigo_pes) ||
            !copiar_campo(pet.nome, sizeof(pet.nome), campos[2]) ||
            !converter_inteiro(campos[3], &pet.codigo_tipo_pet) ||
            !inserir_pet(cabeca, indices, pet)) {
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

ResultadoCargaBinaria carregar_pets_binario(
    NoPet **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
) {
    FILE *arquivo;
    Pet pet;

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
    if (tamanho < 0 || tamanho % (long)sizeof(Pet) != 0 ||
        fseek(arquivo, 0, SEEK_SET) != 0) {
        fclose(arquivo);
        return CARGA_BINARIA_ERRO;
    }

    while (fread(&pet, sizeof(pet), 1, arquivo) == 1) {
        if (!inserir_pet(cabeca, indices, pet)) {
            fprintf(stderr, "Registro de pet invalido em %s.\n",
                    caminho_arquivo);
        }
    }

    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    return erro_leitura || erro_fechamento != 0
        ? CARGA_BINARIA_ERRO
        : CARGA_BINARIA_OK;
}

int salvar_pets_binario(NoPet *cabeca, const char *caminho_arquivo) {
    FILE *arquivo = fopen(caminho_arquivo, "wb");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir %s para gravacao binaria.\n",
                caminho_arquivo);
        return 0;
    }

    int sucesso = 1;
    for (NoPet *no_atual = cabeca; no_atual != NULL;
         no_atual = no_atual->prox) {
        if (fwrite(&no_atual->registro, sizeof(Pet), 1, arquivo) != 1) {
            sucesso = 0;
            break;
        }
    }

    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }
    return sucesso;
}

void processar_select_pet_order_by_nome(
    NoPet *cabeca_pets,
    int filtrar_por_codigo,
    int codigo
) {
    NoArvore *raiz = NULL;
    NoPet *no_atual = cabeca_pets;

    /* A BST temporária recebe apenas os pets correspondentes ao filtro. */
    while (no_atual != NULL) {
        if (!filtrar_por_codigo || no_atual->registro.codigo == codigo) {
            char linha[ARVORE_MAX_LINHA];
            snprintf(linha, sizeof(linha),
                     "Codigo: %d | Codigo Dono: %d | Nome: %s | Codigo Tipo: %d",
                     no_atual->registro.codigo, no_atual->registro.codigo_pes,
                     no_atual->registro.nome, no_atual->registro.codigo_tipo_pet);
            raiz = inserir_arvore(raiz, no_atual->registro.nome, linha);
        }
        no_atual = no_atual->prox;
    }

    printf("\n--- PETS ORDENADOS POR NOME (ÁRVORE BINÁRIA) ---\n");
    if (raiz == NULL) {
        printf("Nenhum pet encontrado para a consulta.\n");
    } else {
        exibir_arvore_em_ordem(raiz);
    }
    printf("----------------------------------------------\n");

    liberar_arvore(raiz);
}
