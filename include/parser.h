#ifndef PARSER_H
#define PARSER_H

#include "comando.h"
#include "fila.h"

/* Reconhece uma instrução SQL-like e preenche Comando; não executa a operação. */
int parse_comando_sql(const char *linha_sql, Comando *comando_saida);

/* Lê linha a linha, informa instruções inválidas e enfileira as válidas. */
int ler_script_arquivo(const char *caminho, FilaComando *fila_geral);

#endif
