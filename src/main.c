#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pessoa.h"
#include "pet.h"
#include "comando.h"

// Caminhos dos arquivos de dados persistentes e do script em lote
#define ARQ_PESSOA "data/pessoa.txt"
#define ARQ_TIPO_PET "data/tipo_pet.txt"
#define ARQ_PET "data/pet.txt"
#define ARQ_SCRIPT "data/script.sql"

void exibir_menu(void) {
    printf("\n====================================================\n");
    printf("     SISTEMA DE GERENCIAMENTO DE PESSOAS E PETS     \n");
    printf("====================================================\n");
    printf("1. Ler e Processar Arquivo Script SQL (%s)\n", ARQ_SCRIPT);
    printf("2. Digitar Comando SQL Interativo no Terminal\n");
    printf("3. Exibir Listas Cadastradas (Dados Brutos)\n");
    printf("4. Exibir Cadastros Ordenados por Nome (Via Arvore BST)\n");
    printf("0. Salvar Alteracoes em Disco e Sair\n");
    printf("----------------------------------------------------\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    // 1. Inicializacao das Listas Duplamente Encadeadas
    NoPessoa *head_pessoa = criar_lista_pessoa();
    NoTipoPet *head_tipo = criar_lista_tipo_pet();
    NoPet *head_pet = criar_lista_pet();

    printf("Carregando dados persistentes do disco...\n");
    carregar_pessoas_arquivo(&head_pessoa, ARQ_PESSOA);
    carregar_tipos_pet_arquivo(&head_tipo, ARQ_TIPO_PET);
    carregar_pets_arquivo(&head_pet, ARQ_PET);
    printf("Carga inicial concluida com sucesso.\n");

    int opcao = -1;
    char buffer_cmd[MAX_SQL];

    while (opcao != 0) {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            continue;
        }
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        switch (opcao) {
            case 1: {
                printf("\n--- PROCESSANDO ARQUIVO DE SCRIPT SQL ---\n");
                FilaComando *f_geral = criar_fila();

                if (f_geral != NULL && ler_script_arquivo(ARQ_SCRIPT, f_geral)) {
                    executar_fila_especifica(f_geral, &head_pessoa, &head_tipo, &head_pet);
                }

                liberar_fila(f_geral);
                break;
            }

            case 2: {
                printf("\nDigite o comando SQL (ex: INSERT INTO pessoa ... ou SELECT * FROM pet ORDER BY nome):\n> ");
                if (fgets(buffer_cmd, sizeof(buffer_cmd), stdin) != NULL) {
                    Comando cmd;
                    if (parse_comando_sql(buffer_cmd, &cmd)) {
                        FilaComando *f_temp = criar_fila();
                        enfileirar(f_temp, cmd);
                        executar_fila_especifica(f_temp, &head_pessoa, &head_tipo, &head_pet);
                        liberar_fila(f_temp);
                    } else {
                        printf("Erro de Sintaxe: Comando nao reconhecido ou formato invalido.\n");
                    }
                }
                break;
            }

            case 3:
                exibir_pessoas(head_pessoa);
                exibir_tipos_pet(head_tipo);
                exibir_pets(head_pet);
                break;

            case 4:
                processar_select_pessoa_order_by_nome(head_pessoa);
                processar_select_tipo_pet_order_by_descricao(head_tipo);
                processar_select_pet_order_by_nome(head_pet);
                break;

            case 0:
                printf("\nSincronizando dados com o disco (%s, %s, %s)...\n", ARQ_PESSOA, ARQ_TIPO_PET, ARQ_PET);
                salvar_pessoas_arquivo(head_pessoa, ARQ_PESSOA);
                salvar_tipos_pet_arquivo(head_tipo, ARQ_TIPO_PET);
                salvar_pets_arquivo(head_pet, ARQ_PET);
                printf("Dados salvos. Encerrando programa...\n");
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    }

    // Desalocacao e Limpeza de Memoria
    liberar_lista_pessoa(&head_pessoa);
    liberar_lista_tipo_pet(&head_tipo);
    liberar_lista_pet(&head_pet);
    printf("Programa finalizado.\n");
    return 0;
}
