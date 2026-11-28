# ==============================================================================
# Makefile para o Projeto: Processamento de Filas e Listas em C
# Disciplina: Estrutura de Dados
# ==============================================================================

# Compilador e flags de compilação
CC = gcc
CFLAGS ?= -Wall -Wextra -std=c99 -g
CPPFLAGS += -Iinclude

# Nome do executável final
TARGET := programa

# Arquivos-fonte (.c) e objetos (.o)
SRCS := \
	src/main.c \
	src/pessoa.c \
	src/pet.c \
	src/comando.c \
	src/arvore_pessoa.c \
	src/arvore_pet.c \
	src/arvore_tipo_pet.c
OBJS := $(SRCS:.c=.o)
DEPS := $(OBJS:.o=.d)

# Regra principal (padrão ao executar apenas 'make')
.PHONY: all clean run
all: $(TARGET)

# Regra de ligação para criar o executável final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)
	@echo "--------------------------------------------------------"
	@echo "Compilação concluída com sucesso! Executável: './$(TARGET)'"
	@echo "--------------------------------------------------------"

# Regra de compilação para cada arquivo objeto .o a partir de seu .c
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

# Regra para limpar os arquivos gerados pela compilação
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)
	@echo "Limpeza concluída (arquivos .o e executável removidos)."

# Regra conveniente para compilar e executar em seguida
run: $(TARGET)
	./$(TARGET)
