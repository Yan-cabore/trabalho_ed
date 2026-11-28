```
# ==============================================================================
# Makefile para o Projeto: Processamento de Filas e Listas em C
# Disciplina: Estrutura de Dados
# ==============================================================================

# Compilador e flags de compilação
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# Nome do executável final
TARGET = programa

# Arquivos-fonte (.c) e objetos (.o)
SRCS = main.c pessoa.c pet.c arvore.c comando.c hash.c
OBJS = $(SRCS:.c=.o)

# Regra principal (padrão ao executar apenas 'make')
all: $(TARGET)

# Regra de ligação para criar o executável final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "--------------------------------------------------------"
	@echo "Compilação concluída com sucesso! Executável: './$(TARGET)'"
	@echo "--------------------------------------------------------"

# Regra de compilação para cada arquivo objeto .o a partir de seu .c
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Regra para limpar os arquivos gerados pela compilação
clean:
	rm -f $(OBJS) $(TARGET)
	@echo "Limpeza concluída (arquivos .o e executável removidos)."

# Regra conveniente para compilar e executar em seguida
run: all
	./$(TARGET)

.PHONY: all clean run
```