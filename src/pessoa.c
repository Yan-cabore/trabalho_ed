#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pessoa.h"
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

static void exibir_pessoa(const Pessoa *pessoa) {
    printf("Codigo: %d | Nome: %s | Fone: %s | Nasc: %s | Endereco: %s\n",
           pessoa->codigo, pessoa->nome, pessoa->fone,
           pessoa->data_nascimento, pessoa->endereco);
}

/* Uma lista vazia é representada por uma cabeça NULL. */
NoPessoa* criar_lista_pessoa(void) {
    return NULL;
}

/* Busca linear usada por duplicidade, atualização, remoção e WHERE codigo. */
NoPessoa* buscar_pessoa_por_codigo(
    NoPessoa *cabeca,
    const IndicesHash *indices,
    int codigo
) {
    if (indices != NULL && indices->pessoas.baldes != NULL) {
        return hash_buscar(&indices->pessoas, codigo);
    }

    NoPessoa *no_atual = cabeca;

    while (no_atual != NULL) {
        if (no_atual->registro.codigo == codigo) {
            return no_atual;
        }

        no_atual = no_atual->prox;
    }

    return NULL;
}

int validar_data_nascimento(const char *data) {
    static const int dias_por_mes[] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int dia;
    int mes;
    int ano;
    int dias_no_mes;

    if (data == NULL || strlen(data) != 10 ||
        data[2] != '/' || data[5] != '/') {
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)data[i])) {
            return 0;
        }
    }

    dia = (data[0] - '0') * 10 + data[1] - '0';
    mes = (data[3] - '0') * 10 + data[4] - '0';
    ano = (data[6] - '0') * 1000 + (data[7] - '0') * 100 +
          (data[8] - '0') * 10 + data[9] - '0';

    if (ano < 1900 || ano > 2099 || mes < 1 || mes > 12) {
        return 0;
    }

    dias_no_mes = dias_por_mes[mes - 1];
    if (mes == 2 && (ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0))) {
        dias_no_mes = 29;
    }

    return dia >= 1 && dia <= dias_no_mes;
}

/* Valida campos obrigatórios, data e unicidade antes de alocar o nó. */
int inserir_pessoa(
    NoPessoa **cabeca,
    IndicesHash *indices,
    Pessoa pessoa_registro
) {
    if (cabeca == NULL || indices == NULL) {
        return 0;
    }

    if (pessoa_registro.nome[0] == '\0') {
        printf("Erro: o nome da pessoa e obrigatorio.\n");
        return 0;
    }
    if (!validar_data_nascimento(pessoa_registro.data_nascimento)) {
        printf("Erro: data invalida; use dd/mm/aaaa, com ano de 1900 a 2099.\n");
        return 0;
    }

    if (buscar_pessoa_por_codigo(*cabeca, indices, pessoa_registro.codigo) != NULL) {
        printf("Erro: Ja existe uma pessoa cadastrada com o codigo %d.\n", pessoa_registro.codigo);
        return 0;
    }

    NoPessoa *novo_no = (NoPessoa*) malloc(sizeof(NoPessoa));

    if (novo_no == NULL) {
        printf("Erro: Falha de alocacao de memoria para Pessoa.\n");
        return 0;
    }

    novo_no->registro = pessoa_registro;
    novo_no->prox = NULL;
    novo_no->ant = NULL;

    if (!hash_inserir(&indices->pessoas, pessoa_registro.codigo, novo_no)) {
        free(novo_no);
        fprintf(stderr, "Erro: nao foi possivel indexar a pessoa.\n");
        return 0;
    }

    if (*cabeca == NULL) {
        *cabeca = novo_no;
    } else {
        NoPessoa *no_atual = *cabeca;

        while (no_atual->prox != NULL) {
            no_atual = no_atual->prox;
        }

        no_atual->prox = novo_no;
        novo_no->ant = no_atual;
    }

    return 1;
}

int atualizar_pessoa(
    NoPessoa *cabeca,
    const IndicesHash *indices,
    Pessoa pessoa_registro,
    int alterar_nome,
    int alterar_fone,
    int alterar_data,
    int alterar_endereco
) {
    NoPessoa *no_encontrado =
        buscar_pessoa_por_codigo(cabeca, indices, pessoa_registro.codigo);

    if (no_encontrado == NULL) {
        printf("Erro: Pessoa com codigo %d nao encontrada.\n", pessoa_registro.codigo);
        return 0;
    }

    /* Valida tudo antes de mudar qualquer campo para evitar atualização parcial. */
    if (alterar_nome && pessoa_registro.nome[0] == '\0') {
        printf("Erro: nome da pessoa nao pode ficar vazio.\n");
        return 0;
    }

    if (alterar_data && !validar_data_nascimento(pessoa_registro.data_nascimento)) {
        printf("Erro: data de nascimento invalida (anos permitidos: 1900 a 2099).\n");
        return 0;
    }

    if (alterar_nome) {
        snprintf(no_encontrado->registro.nome, sizeof(no_encontrado->registro.nome), "%s", pessoa_registro.nome);
    }

    if (alterar_fone) {
        snprintf(no_encontrado->registro.fone, sizeof(no_encontrado->registro.fone), "%s", pessoa_registro.fone);
    }

    if (alterar_data) {
        snprintf(no_encontrado->registro.data_nascimento,
                 sizeof(no_encontrado->registro.data_nascimento), "%s", pessoa_registro.data_nascimento);
    }

    if (alterar_endereco) {
        snprintf(no_encontrado->registro.endereco, sizeof(no_encontrado->registro.endereco), "%s", pessoa_registro.endereco);
    }

    return 1;
}

int remover_pessoa(
    NoPessoa **cabeca,
    IndicesHash *indices,
    int codigo,
    NoPet *cabeca_pets
) {
    if (cabeca == NULL || *cabeca == NULL || indices == NULL) {
        return 0;
    }

    NoPessoa *no_encontrado = buscar_pessoa_por_codigo(*cabeca, indices, codigo);

    if (no_encontrado == NULL) {
        printf("Erro: Pessoa com codigo %d nao encontrada.\n", codigo);
        return 0;
    }

    /* A chave estrangeira impede remover a pessoa enquanto houver pets ligados. */
    if (possui_pets_associados(cabeca_pets, codigo)) {
        printf("Erro de Integridade: Nao e possivel remover a pessoa (%d) pois ela possui pet(s) associado(s).\n", codigo);
        return 0;
    }

    if (!hash_remover(&indices->pessoas, codigo)) {
        fprintf(stderr, "Erro interno: pessoa ausente do indice hash.\n");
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

void exibir_pessoas(NoPessoa *cabeca) {
    NoPessoa *no_atual = cabeca;

    printf("\n--- LISTA DE PESSOAS ---\n");

    if (no_atual == NULL) {
        printf("Nenhuma pessoa cadastrada.\n");
        return;
    }

    while (no_atual != NULL) {
        exibir_pessoa(&no_atual->registro);

        no_atual = no_atual->prox;
    }

    printf("------------------------\n\n");
}

void exibir_pessoa_por_codigo(
    NoPessoa *cabeca, const IndicesHash *indices, int codigo
) {
    NoPessoa *pessoa = buscar_pessoa_por_codigo(cabeca, indices, codigo);
    if (pessoa == NULL) {
        printf("Nenhuma pessoa encontrada com codigo %d.\n", codigo);
        return;
    }
    exibir_pessoa(&pessoa->registro);
}

void liberar_lista_pessoa(NoPessoa **cabeca) {
    if (cabeca == NULL) {
        return;
    }

    NoPessoa *no_atual = *cabeca;

    while (no_atual != NULL) {
        NoPessoa *no_temporario = no_atual;
        no_atual = no_atual->prox;
        free(no_temporario);
    }

    *cabeca = NULL;
}

int importar_pessoas_texto(
    NoPessoa **cabeca,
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

    /* Separar por ';' preserva campos opcionais vazios, como telefone. */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *campos[5];
        Pessoa pessoa = {0};
        numero_linha++;

        if (separar_campos(linha, campos, 5) != 5 ||
            !converter_inteiro(campos[0], &pessoa.codigo) ||
            !copiar_campo(pessoa.nome, sizeof(pessoa.nome), campos[1]) ||
            !copiar_campo(pessoa.fone, sizeof(pessoa.fone), campos[2]) ||
            !copiar_campo(pessoa.data_nascimento,
                          sizeof(pessoa.data_nascimento), campos[3]) ||
            !copiar_campo(pessoa.endereco, sizeof(pessoa.endereco), campos[4]) ||
            !inserir_pessoa(cabeca, indices, pessoa)) {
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

ResultadoCargaBinaria carregar_pessoas_binario(
    NoPessoa **cabeca,
    IndicesHash *indices,
    const char *caminho_arquivo
) {
    FILE *arquivo;
    Pessoa pessoa;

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
    if (tamanho < 0 || tamanho % (long)sizeof(Pessoa) != 0 ||
        fseek(arquivo, 0, SEEK_SET) != 0) {
        fclose(arquivo);
        return CARGA_BINARIA_ERRO;
    }

    while (fread(&pessoa, sizeof(pessoa), 1, arquivo) == 1) {
        if (!inserir_pessoa(cabeca, indices, pessoa)) {
            fprintf(stderr, "Registro de pessoa invalido em %s.\n",
                    caminho_arquivo);
        }
    }

    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    return erro_leitura || erro_fechamento != 0
        ? CARGA_BINARIA_ERRO
        : CARGA_BINARIA_OK;
}

int salvar_pessoas_binario(NoPessoa *cabeca, const char *caminho_arquivo) {
    FILE *arquivo = fopen(caminho_arquivo, "wb");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir %s para gravacao binaria.\n",
                caminho_arquivo);
        return 0;
    }

    int sucesso = 1;
    for (NoPessoa *no_atual = cabeca; no_atual != NULL;
         no_atual = no_atual->prox) {
        /* Grava Pessoa, nao NoPessoa: ant/prox sao enderecos temporarios. */
        if (fwrite(&no_atual->registro, sizeof(Pessoa), 1, arquivo) != 1) {
            sucesso = 0;
            break;
        }
    }

    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }
    return sucesso;
}

void processar_select_pessoa_order_by_nome(
    NoPessoa *cabeca_pessoas,
    int filtrar_por_codigo,
    int codigo
) {
    NoArvore *raiz = NULL;
    NoPessoa *no_atual = cabeca_pessoas;

    /* Copia apenas os resultados filtrados para a BST temporária. */
    while (no_atual != NULL) {
        if (!filtrar_por_codigo || no_atual->registro.codigo == codigo) {
            char linha[ARVORE_MAX_LINHA];
            snprintf(linha, sizeof(linha),
                     "Codigo: %d | Nome: %s | Fone: %s | Nasc: %s | Endereco: %s",
                     no_atual->registro.codigo, no_atual->registro.nome, no_atual->registro.fone,
                     no_atual->registro.data_nascimento, no_atual->registro.endereco);
            raiz = inserir_arvore(raiz, no_atual->registro.nome, linha);
        }
        no_atual = no_atual->prox;
    }

    printf("\n--- PESSOAS ORDENADAS POR NOME (ÁRVORE BINÁRIA) ---\n");
    if (raiz == NULL) {
        printf("Nenhuma pessoa encontrada para a consulta.\n");
    } else {
        exibir_arvore_em_ordem(raiz);
    }
    printf("----------------------------------------------------\n");

    liberar_arvore(raiz);
}
