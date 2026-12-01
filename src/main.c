#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comando.h"
#include "executor.h"
#include "fila.h"
#include "parser.h"
#include "pessoa.h"
#include "pet.h"
#include "tipo_pet.h"

/* Caminhos relativos ao diretório de execução do programa. */
#define ARQ_PESSOA_BIN "data/pessoa.dat"
#define ARQ_TIPO_PET_BIN "data/tipo_pet.dat"
#define ARQ_PET_BIN "data/pet.dat"
#define ARQ_PESSOA_TEXTO "data/pessoa.txt"
#define ARQ_TIPO_PET_TEXTO "data/tipo_pet.txt"
#define ARQ_PET_TEXTO "data/pet.txt"
#define ARQ_SCRIPT "data/script.sql"

/* Valores internos usados para distinguir entrada inválida de EOF. */
#define OPCAO_INVALIDA (-1)
#define OPCAO_FIM_ENTRADA (-2)

/* Mantém juntas as cabeças das três listas usadas pela aplicação. */
typedef struct {
    NoPessoa *pessoas;
    NoTipoPet *tipos_pet;
    NoPet *pets;
    IndicesHash indices;
} DadosAplicacao;

/*
 * Lê uma linha sem deixar o restante de uma entrada grande no stdin.
 * Retorna 1 para linha válida, 0 para EOF e -1 para linha longa demais.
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

/* Converte o texto digitado no menu para uma opção de 0 a 4. */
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

/* Cria listas vazias e carrega os registros persistidos em seus arquivos. */
static int carregar_dados(DadosAplicacao *dados) {
    ResultadoCargaBinaria resultado;

    dados->pessoas = criar_lista_pessoa();
    dados->tipos_pet = criar_lista_tipo_pet();
    dados->pets = criar_lista_pet();

    if (!indices_hash_inicializar(&dados->indices, 101)) {
        fprintf(stderr, "Erro ao inicializar os indices hash.\n");
        return 0;
    }

    printf("Carregando dados persistentes...\n");
    resultado = carregar_pessoas_binario(
        &dados->pessoas, &dados->indices, ARQ_PESSOA_BIN);
    if (resultado == CARGA_BINARIA_AUSENTE) {
        if (!importar_pessoas_texto(
                &dados->pessoas, &dados->indices, ARQ_PESSOA_TEXTO)) {
            fprintf(stderr, "Erro ao importar pessoas do arquivo de texto.\n");
            return 0;
        }
    } else if (resultado == CARGA_BINARIA_ERRO) {
        fprintf(stderr, "Erro ao ler o arquivo binario de pessoas.\n");
        return 0;
    }

    resultado = carregar_tipos_pet_binario(
        &dados->tipos_pet, &dados->indices, ARQ_TIPO_PET_BIN);
    if (resultado == CARGA_BINARIA_AUSENTE) {
        if (!importar_tipos_pet_texto(
                &dados->tipos_pet, &dados->indices, ARQ_TIPO_PET_TEXTO)) {
            fprintf(stderr, "Erro ao importar tipos de pet do arquivo de texto.\n");
            return 0;
        }
    } else if (resultado == CARGA_BINARIA_ERRO) {
        fprintf(stderr, "Erro ao ler o arquivo binario de tipos de pet.\n");
        return 0;
    }

    resultado = carregar_pets_binario(
        &dados->pets, &dados->indices, ARQ_PET_BIN);
    if (resultado == CARGA_BINARIA_AUSENTE) {
        if (!importar_pets_texto(
                &dados->pets, &dados->indices, ARQ_PET_TEXTO)) {
            fprintf(stderr, "Erro ao importar pets do arquivo de texto.\n");
            return 0;
        }
    } else if (resultado == CARGA_BINARIA_ERRO) {
        fprintf(stderr, "Erro ao ler o arquivo binario de pets.\n");
        return 0;
    }

    printf("Dados carregados.\n");
    return 1;
}

/* Libera os nós das três listas ao encerrar o programa. */
static void liberar_dados(DadosAplicacao *dados) {
    /* Os índices guardam ponteiros para nós; liberamos primeiro as entradas. */
    indices_hash_destruir(&dados->indices);
    liberar_lista_pessoa(&dados->pessoas);
    liberar_lista_tipo_pet(&dados->tipos_pet);
    liberar_lista_pet(&dados->pets);
}

/* Salva todas as listas, tentando cada arquivo mesmo se outro falhar. */
static int salvar_dados(const DadosAplicacao *dados) {
    int sucesso = 1;

    printf("\nSalvando dados binarios em %s, %s e %s...\n",
           ARQ_PESSOA_BIN, ARQ_TIPO_PET_BIN, ARQ_PET_BIN);

    if (!salvar_pessoas_binario(dados->pessoas, ARQ_PESSOA_BIN)) {
        sucesso = 0;
    }
    if (!salvar_tipos_pet_binario(dados->tipos_pet, ARQ_TIPO_PET_BIN)) {
        sucesso = 0;
    }
    if (!salvar_pets_binario(dados->pets, ARQ_PET_BIN)) {
        sucesso = 0;
    }

    if (sucesso) {
        printf("Dados salvos com sucesso.\n");
    } else {
        fprintf(stderr, "Um ou mais arquivos de dados nao puderam ser salvos.\n");
    }

    return sucesso;
}

/*
 * Lê comandos para uma fila geral, separa-os por entidade e executa as três
 * filas preservando a ordem original pelo campo ordem_script.
 */
static void processar_script(DadosAplicacao *dados) {
    FilaComando *geral = criar_fila();
    FilaComando *pessoas = criar_fila();
    FilaComando *tipos_pet = criar_fila();
    FilaComando *pets = criar_fila();

    if (geral == NULL || pessoas == NULL || tipos_pet == NULL || pets == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar as filas de comandos.\n");
        liberar_fila(geral);
        liberar_fila(pessoas);
        liberar_fila(tipos_pet);
        liberar_fila(pets);
        return;
    }

    printf("\nProcessando o script %s...\n", ARQ_SCRIPT);
    if (ler_script_arquivo(ARQ_SCRIPT, geral) &&
        triar_fila_geral(geral, pessoas, tipos_pet, pets)) {
        executar_filas_especificas(
            pessoas, tipos_pet, pets,
            &dados->pessoas, &dados->tipos_pet, &dados->pets,
            &dados->indices);
    }

    liberar_fila(geral);
    liberar_fila(pessoas);
    liberar_fila(tipos_pet);
    liberar_fila(pets);
}

/* O modo interativo usa o mesmo fluxo de filas para uma única instrução. */
static void processar_comando_interativo(DadosAplicacao *dados) {
    char linha[MAX_SQL];
    Comando comando;
    FilaComando *geral;
    FilaComando *pessoas;
    FilaComando *tipos_pet;
    FilaComando *pets;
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

    geral = criar_fila();
    pessoas = criar_fila();
    tipos_pet = criar_fila();
    pets = criar_fila();
    if (geral == NULL || pessoas == NULL || tipos_pet == NULL || pets == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar as filas de comandos.\n");
        liberar_fila(geral);
        liberar_fila(pessoas);
        liberar_fila(tipos_pet);
        liberar_fila(pets);
        return;
    }

    if (enfileirar(geral, comando) &&
        triar_fila_geral(geral, pessoas, tipos_pet, pets)) {
        executar_filas_especificas(
            pessoas, tipos_pet, pets,
            &dados->pessoas, &dados->tipos_pet, &dados->pets,
            &dados->indices);
    } else {
        fprintf(stderr, "Erro: nao foi possivel enfileirar o comando.\n");
    }
    liberar_fila(geral);
    liberar_fila(pessoas);
    liberar_fila(tipos_pet);
    liberar_fila(pets);
}

/* Exibe os registros diretamente das listas, sem ordenação. */
static void exibir_cadastros(const DadosAplicacao *dados) {
    exibir_pessoas(dados->pessoas);
    exibir_tipos_pet(dados->tipos_pet);
    exibir_pets(dados->pets);
}

/* Usa uma BST temporária por entidade para apresentar os registros ordenados. */
static void exibir_cadastros_ordenados(const DadosAplicacao *dados) {
    processar_select_pessoa_order_by_nome(dados->pessoas, 0, 0);
    processar_select_tipo_pet_order_by_descricao(dados->tipos_pet, 0, 0);
    processar_select_pet_order_by_nome(dados->pets, 0, 0);
}

int main(void) {
    DadosAplicacao dados = {0};
    int continuar = 1;
    int sucesso = 1;

    /* A carga inicial ocorre antes de aceitar comandos do usuário. */
    if (!carregar_dados(&dados)) {
        liberar_dados(&dados);
        return EXIT_FAILURE;
    }

    while (continuar) {
        int opcao;

        exibir_menu();
        opcao = ler_opcao_menu();

        /* EOF encerra como a opção 0, salvando os dados antes de sair. */
        if (opcao == OPCAO_FIM_ENTRADA) {
            printf("\nEntrada encerrada; salvando os dados antes de sair.\n");
            opcao = 0;
        }

        switch (opcao) {
            case 0:
                /* Persistimos o estado final das listas antes de liberá-las. */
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
