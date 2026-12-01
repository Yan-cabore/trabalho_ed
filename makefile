
CC = gcc
CFLAGS ?= -Wall -Wextra -std=c99 -g
CPPFLAGS += -Iinclude

TARGET := programa

SRCS := \
	src/main.c \
	src/pessoa.c \
	src/tipo_pet.c \
	src/pet.c \
	src/parser.c \
	src/fila.c \
	src/executor.c \
	src/arvore.c \
	src/hash.c
OBJS := $(SRCS:.c=.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean run
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)
	@echo "--------------------------------------------------------"
	@echo "Compilação concluída com sucesso! Executável: './$(TARGET)'"
	@echo "--------------------------------------------------------"

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)
	@echo "Limpeza concluída (arquivos .o e executável removidos)."

run: $(TARGET)
	./$(TARGET)
