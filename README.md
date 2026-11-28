# 🐾 MiniRegistro em C

**Minigerenciador de pessoas e pets com comandos SQL-like**

Projeto desenvolvido para a disciplina de **Estrutura de Dados**, do curso de Engenharia da Computação do Instituto Federal do Ceará (IFCE) – Campus Fortaleza.

Alunos responsáveis:
- Carlos Yan Matos Ferreira
- Guilherme Alves Fonseca

O MiniRegistro é um projeto acadêmico em C para cadastro e consulta de **Pessoas**, **Tipos de Pets** e **Pets**. Os dados são mantidos em listas duplamente encadeadas, e os comandos SQL-like são organizados em filas. Uma árvore binária de busca (BST) é usada para exibir registros ordenados.

> **Estado do projeto:** esta documentação descreve o código presente no repositório. A tabela hash ainda não foi implementada, e há diferenças entre os caminhos e a configuração de compilação e a estrutura atual dos arquivos (detalhadas abaixo).

---

## 📌 Funcionalidades Principais

### Persistência de Dados
- O programa tenta carregar `pessoa.txt`, `tipo_pet.txt` e `pet.txt` para as respectivas listas ao iniciar.
- Ao escolher a opção de saída, grava os registros nesses arquivos.
- Os arquivos são abertos por caminhos relativos ao diretório de execução. Se não existirem, o código tenta criá-los.
- Os formatos usados são separados por ponto e vírgula:
  - Pessoa: `codigo;nome;fone;data_nascimento;endereco`
  - Tipo de pet: `codigo;descricao`
  - Pet: `codigo;codigo_pes;nome;codigo_tipo_pet`

### Ingestão e Validação de Scripts
- O parser reconhece comandos SQL-like para as entidades `pessoa`, `tipo_pet` e `pet`.
- O script de exemplo está em `data/script.sql`.
- O parser reconhece `INSERT`, `UPDATE`, `DELETE` e `SELECT`, mas o executor atualmente realiza **inserções, exclusões e consultas**. O caminho de execução de `UPDATE` ainda não está implementado.
- A sintaxe aceita é limitada e não corresponde a um parser SQL completo.

### Processamento Orientado a Filas

No processamento de um script, o código:

1. Lê e enfileira os comandos reconhecidos em uma fila geral.
2. Distribui os comandos para filas específicas por entidade (`Pessoa`, `Tipo_Pet` e `Pet`).
3. Executa as filas de entidades nessa ordem, aplicando as operações às listas.

### Integridade dos Registros

- As inserções verificam a unicidade dos códigos de pessoas, tipos de pets e pets.
- Ao inserir um pet, o código da pessoa proprietária e o código do tipo precisam corresponder a registros existentes.
- A remoção de uma pessoa ou de um tipo de pet é recusada quando ainda existem pets associados.
- Essas verificações percorrem as listas; **não há indexação hash nem garantia de consultas em O(1)**.

### Ordenação com Árvore Binária de Busca (BST)

- As consultas ordenadas constroem uma BST temporária a partir dos registros da lista.
- O percurso *in-order* exibe pessoas e pets por nome e tipos de pets por descrição.
- A árvore é liberada após a exibição.

### Tabela Hash — planejada, ainda não implementada

Os arquivos `include/hash.h` e `src/hash.c` existem, mas estão vazios. `main.c` contém referências preparadas para criar e liberar uma tabela hash; sem a implementação e as declarações correspondentes, ela não indexa registros nem participa das validações.

---

## 📁 Estrutura do Projeto

Os cabeçalhos ficam em `include/`, as implementações em `src/` e o script de exemplo em `data/`.

```text
.
├── include/
│   ├── arvore.h
│   ├── comando.h
│   ├── hash.h
│   ├── pessoa.h
│   └── pet.h
├── src/
│   ├── arvore.c            # BST e exibição ordenada
│   ├── comando.c           # Filas, parser e execução dos comandos
│   ├── hash.c              # Vazio; implementação planejada
│   ├── main.c              # Menu e fluxo principal
│   ├── pessoa.c            # Lista e persistência de pessoas
│   └── pet.c               # Listas, integridade e persistência de tipos e pets
│
├── data/
│   └── script.sql          # Script de exemplo
├── makefile                # Configuração de compilação
├── .gitignore
└── README.md
```

## ▶️ Menu do programa

O menu definido em `src/main.c` oferece opções para processar o script, digitar um comando, exibir as listas, exibir os registros ordenados e salvar os dados ao sair.

## ⚠️ Observações sobre execução e compilação

- O programa procura `script.sql` no diretório de execução, mas o script versionado está em `data/script.sql`. Os arquivos de persistência também são procurados no diretório de execução, não dentro de `data/`.
- O `makefile` lista fontes como `main.c` na raiz, enquanto os arquivos estão em `src/`; os cabeçalhos, por sua vez, estão em `include/`. Portanto, a configuração atual não corresponde à estrutura do repositório e não deve ser considerada um comando de compilação pronto.
- A integração da tabela hash também está incompleta. O código precisa ser alinhado antes de se afirmar que a compilação e a execução estão prontas no estado atual.
