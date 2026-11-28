#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pessoa.h"
#include "pet.h"
#include "arvore.h"
#include "comando.h"
#include "hash.h"

// Caminhos dos arquivos de dados persistentes e do script em lote
#define ARQ_PESSOA "pessoa.txt"
#define ARQ_TIPO_PET "tipo_pet.txt"
#define ARQ_PET "pet.txt"
#define ARQ_SCRIPT "script.sql"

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

    // 2. Inicializacao da Tabela Hash (Interface para integracao do seu colega)
    TabelaHash *hash_tabela = criar_hash(101);

    printf("Carregando dados persistentes do disco...\n");
    carregar_pessoas_arquivo(&head_pessoa, ARQ_PESSOA);
    carregar_tipos_pet_arquivo(&head_tipo, ARQ_TIPO_PET);
    carregar_pets_arquivo(&head_pet, ARQ_PET);
    printf("Carga inicial concluida com sucesso.\n");

    int opcao = -1;
    char buffer_cmd;

    while (opcao != 0) {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // Limpa o \n apos a leitura do inteiro

        switch (opcao) {
            case 1: {
                printf("\n--- PROCESSANDO ARQUIVO DE SCRIPT SQL ---\n");
                FilaComando *f_geral = criar_fila();
                FilaComando *f_pessoa = criar_fila();
                FilaComando *f_tipo = criar_fila();
                FilaComando *f_pet = criar_fila();

                if (ler_script_arquivo(ARQ_SCRIPT, f_geral)) {
                    // Triagem: Fila Geral -> Filas Especificas
                    triar_fila_geral(f_geral, f_pessoa, f_tipo, f_pet);

                    // Execucao sequencial das Filas Especificas
                    printf("\n>>> Executando Fila Especifica: PESSOA <<<\n");
                    executar_fila_especifica(f_pessoa, &head_pessoa, &head_tipo, &head_pet);

                    printf("\n>>> Executando Fila Especifica: TIPO_PET <<<\n");
                    executar_fila_especifica(f_tipo, &head_pessoa, &head_tipo, &head_pet);

                    printf("\n>>> Executando Fila Especifica: PET <<<\n");
                    executar_fila_especifica(f_pet, &head_pessoa, &head_tipo, &head_pet);
                }

                liberar_fila(f_geral);
                liberar_fila(f_pessoa);
                liberar_fila(f_tipo);
                liberar_fila(f_pet);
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
                exibir_pessoas_ordenado(head_pessoa);
                exibir_tipos_pet_ordenado(head_tipo);
                exibir_pets_ordenado(head_pet);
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
    liberar_hash(hash_tabela);

    printf("Programa finalizado.\n");
    return 0;
}