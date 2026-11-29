
CC = gcc
CFLAGS ?= -Wall -Wextra -std=c99 -g
CPPFLAGS += -Iinclude

TARGET := programa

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
