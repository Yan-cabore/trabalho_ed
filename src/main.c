#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comando.h"
#include "pessoa.h"
#include "pet.h"

#define ARQ_PESSOA "data/pessoa.txt"
#define ARQ_TIPO_PET "data/tipo_pet.txt"
#define ARQ_PET "data/pet.txt"
#define ARQ_SCRIPT "data/script.sql"

#define OPCAO_INVALIDA (-1)
#define OPCAO_FIM_ENTRADA (-2)

typedef struct {
    NoPessoa *pessoas;
    NoTipoPet *tipos_pet;
    NoPet *pets;
} DadosAplicacao;

/*
 * Lê uma linha sem deixar o restante de uma entrada grande no stdin.
 * Retorna 1 para uma linha válida, 0 para EOF e -1 se a linha for longa.
 */
static int ler_linha(char *buffer, size_t capacidade) {
    size_t tamanho;
    int caractere;

    if (fgets(buffer, (int)capacidade, stdin) == NULL) {
        return 0;
    }

    tamanho = strlen(buffer);
    if (tamanho > 0 && buffer[tamanho - 1] == '\n') {
        buffer[tamanho - 1] = '\0';
        return 1;
    }

    caractere = getchar();
    if (caractere == EOF || caractere == '\n') {
        return 1;
    }

    while (caractere != '\n' && caractere != EOF) {
        caractere = getchar();
    }
    return -1;
}

static void exibir_menu(void) {
    printf("\n====================================================\n");
    printf("     SISTEMA DE GERENCIAMENTO DE PESSOAS E PETS     \n");
    printf("====================================================\n");
    printf("1. Ler e processar script SQL (%s)\n", ARQ_SCRIPT);
    printf("2. Digitar um comando SQL\n");
    printf("3. Exibir cadastros\n");
    printf("4. Exibir cadastros ordenados\n");
    printf("0. Salvar e sair\n");
    printf("----------------------------------------------------\n");
    printf("Escolha uma opcao: ");
}

static int ler_opcao_menu(void) {
    char linha[64];
    char *fim;
    long opcao;
    int resultado = ler_linha(linha, sizeof(linha));

    if (resultado == 0) {
        return OPCAO_FIM_ENTRADA;
    }
    if (resultado < 0) {
        return OPCAO_INVALIDA;
    }

    errno = 0;
    opcao = strtol(linha, &fim, 10);
    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (errno == ERANGE || fim == linha || *fim != '\0' ||
        opcao < 0 || opcao > 4) {
        return OPCAO_INVALIDA;
    }

    return (int)opcao;
}

static int carregar_dados(DadosAplicacao *dados) {
    dados->pessoas = criar_lista_pessoa();
    dados->tipos_pet = criar_lista_tipo_pet();
    dados->pets = criar_lista_pet();

    printf("Carregando dados persistentes...\n");
    if (!carregar_pessoas_arquivo(&dados->pessoas, ARQ_PESSOA) ||
        !carregar_tipos_pet_arquivo(&dados->tipos_pet, ARQ_TIPO_PET) ||
        !carregar_pets_arquivo(&dados->pets, ARQ_PET)) {
        fprintf(stderr, "Erro ao carregar os dados. O programa sera encerrado.\n");
        return 0;
    }

    printf("Dados carregados.\n");
    return 1;
}

static void liberar_dados(DadosAplicacao *dados) {
    liberar_lista_pessoa(&dados->pessoas);
    liberar_lista_tipo_pet(&dados->tipos_pet);
    liberar_lista_pet(&dados->pets);
}

static int salvar_dados(const DadosAplicacao *dados) {
    int sucesso = 1;

    printf("\nSalvando dados em %s, %s e %s...\n",
           ARQ_PESSOA, ARQ_TIPO_PET, ARQ_PET);

    if (!salvar_pessoas_arquivo(dados->pessoas, ARQ_PESSOA)) {
        sucesso = 0;
    }
    if (!salvar_tipos_pet_arquivo(dados->tipos_pet, ARQ_TIPO_PET)) {
        sucesso = 0;
    }
    if (!salvar_pets_arquivo(dados->pets, ARQ_PET)) {
        sucesso = 0;
    }

    if (sucesso) {
        printf("Dados salvos com sucesso.\n");
    } else {
        fprintf(stderr, "Um ou mais arquivos de dados nao puderam ser salvos.\n");
    }

    return sucesso;
}

static void processar_script(DadosAplicacao *dados) {
    FilaComando *fila = criar_fila();

    if (fila == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar a fila de comandos.\n");
        return;
    }

    printf("\nProcessando o script %s...\n", ARQ_SCRIPT);
    if (ler_script_arquivo(ARQ_SCRIPT, fila)) {
        /* Executa na ordem do arquivo para preservar dependências entre comandos. */
        executar_fila_especifica(
            fila, &dados->pessoas, &dados->tipos_pet, &dados->pets);
    }

    liberar_fila(fila);
}

static void processar_comando_interativo(DadosAplicacao *dados) {
    char linha[MAX_SQL];
    Comando comando;
    FilaComando *fila;
    int resultado;

    printf("Digite um comando SQL:\n> ");
    resultado = ler_linha(linha, sizeof(linha));
    if (resultado == 0) {
        return;
    }
    if (resultado < 0) {
        fprintf(stderr, "Comando muito longo; limite de %d caracteres.\n",
                MAX_SQL - 1);
        return;
    }
    if (!parse_comando_sql(linha, &comando)) {
        fprintf(stderr, "Comando SQL invalido ou nao suportado.\n");
        return;
    }

    fila = criar_fila();
    if (fila == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar a fila de comandos.\n");
        return;
    }

    if (enfileirar(fila, comando)) {
        executar_fila_especifica(
            fila, &dados->pessoas, &dados->tipos_pet, &dados->pets);
    } else {
        fprintf(stderr, "Erro: nao foi possivel enfileirar o comando.\n");
    }
    liberar_fila(fila);
}

static void exibir_cadastros(const DadosAplicacao *dados) {
    exibir_pessoas(dados->pessoas);
    exibir_tipos_pet(dados->tipos_pet);
    exibir_pets(dados->pets);
}

static void exibir_cadastros_ordenados(const DadosAplicacao *dados) {
    processar_select_pessoa_order_by_nome(dados->pessoas);
    processar_select_tipo_pet_order_by_descricao(dados->tipos_pet);
    processar_select_pet_order_by_nome(dados->pets);
}

int main(void) {
    DadosAplicacao dados = {0};
    int continuar = 1;
    int sucesso = 1;

    if (!carregar_dados(&dados)) {
        liberar_dados(&dados);
        return EXIT_FAILURE;
    }

    while (continuar) {
        int opcao;

        exibir_menu();
        opcao = ler_opcao_menu();

        if (opcao == OPCAO_FIM_ENTRADA) {
            printf("\nEntrada encerrada; salvando os dados antes de sair.\n");
            opcao = 0;
        }

        switch (opcao) {
            case 0:
                sucesso = salvar_dados(&dados);
                continuar = 0;
                break;
            case 1:
                processar_script(&dados);
                break;
            case 2:
                processar_comando_interativo(&dados);
                break;
            case 3:
                exibir_cadastros(&dados);
                break;
            case 4:
                exibir_cadastros_ordenados(&dados);
                break;
            default:
                printf("Opcao invalida. Escolha um numero entre 0 e 4.\n");
                break;
        }
    }

    liberar_dados(&dados);
    printf("Programa finalizado.\n");
    return sucesso ? EXIT_SUCCESS : EXIT_FAILURE;
}
