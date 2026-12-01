#ifndef PARSER_H
#define PARSER_H

#include "comando.h"
#include "fila.h"

int parse_comando_sql(const char *linha_sql, Comando *comando_saida);

int ler_script_arquivo(const char *caminho, FilaComando *fila_geral);

#endif
