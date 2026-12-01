# MiniRegistro em C

Projeto acadêmico de Estrutura de Dados para cadastrar pessoas, tipos de pets e pets usando listas duplamente encadeadas, filas de comandos e uma árvore binária de busca para consultas ordenadas.

## Compilar e executar

Na raiz do repositório:

```sh
make
./programa
```

Também é possível usar `make run`. O menu oferece:

1. Processar `data/script.sql`.
2. Digitar uma instrução SQL-like.
3. Exibir os registros.
4. Exibir registros ordenados.
0. Salvar e sair.

`make clean` remove apenas os artefatos da compilação; não remove os arquivos de dados.

## Organização

```text
include/
  comando.h    tipos da instrução SQL-like
  executor.h   interface do executor
  fila.h       interface das filas
  parser.h     interface do parser e leitor de script
  pessoa.h     registro e operações de pessoa
  tipo_pet.h   registro e operações de tipo de pet
  pet.h        registro e operações de pet
  arvore.h     BST genérica para exibição ordenada

src/
  main.c       menu, inicialização e coordenação
  parser.c     reconhecimento e validação sintática das instruções
  fila.c       fila geral e separação por entidade
  executor.c   aplicação das operações aos cadastros
  pessoa.c     lista, validações e persistência de pessoas
  tipo_pet.c   lista, validações e persistência de tipos
  pet.c        lista, vínculos e persistência de pets
  arvore.c     inserção, percurso em ordem e liberação da BST

data/
  script.sql   script de exemplo
  pessoa.dat   registros binários de pessoas
  tipo_pet.dat registros binários de tipos
  pet.dat      registros binários de pets
  *.txt        formato textual legado, importado se o .dat não existir
```

## Fluxo dos comandos

O programa carrega os três arquivos de dados ao iniciar. No modo script, lê cada linha, converte instruções reconhecidas em `Comando` e as coloca inicialmente numa fila geral. Em seguida, distribui-as para filas de pessoa, tipo de pet e pet. O executor consulta a ordem original de cada comando para processar as três filas sem alterar a sequência do script.

No modo interativo, uma instrução passa pelo mesmo parser, fila e executor. A sintaxe é SQL-like e limitada aos formatos aceitos pelo parser; não é um mecanismo SQL completo.

O parser aceita:

- `INSERT` com colunas nomeadas em ordens variadas; `fone` e `endereco` de pessoa são opcionais;
- `UPDATE` de campos suportados, usando `WHERE codigo = ...`;
- `DELETE` usando `WHERE codigo = ...`;
- `SELECT *`, opcionalmente filtrado por `WHERE codigo = ...`;
- `ORDER BY nome` para pessoas/pets e `ORDER BY descricao` para tipos.

O parser valida a estrutura da instrução. As funções de cadastro aplicam as regras dos dados: códigos únicos, pessoa e tipo existentes para cada pet e bloqueio da remoção de pessoa/tipo ainda referenciados.

## Estruturas de dados e validações

- As três entidades são armazenadas em listas duplamente encadeadas.
- Cada instrução válida é distribuída a uma fila da entidade correspondente.
- Para `SELECT ... ORDER BY`, os resultados (já filtrados, se houver `WHERE`) são inseridos numa BST temporária, percorrida em ordem e liberada após a exibição.
- Pessoa requer código, nome e data `dd/mm/yyyy`; telefone e endereço podem ficar vazios. A data aceita meses de 1 a 12, dias válidos do calendário e anos entre 1900 e 2099, inclusive.
- Tipo de pet requer código e descrição.
- Pet requer código, pessoa proprietária e tipo de pet existentes, além do nome.

## Persistência

As listas são persistidas em binário nos arquivos `data/pessoa.dat`, `data/tipo_pet.dat` e `data/pet.dat`, ao escolher a opção 0. Cada arquivo contém registros (`Pessoa`, `TipoPet` ou `Pet`), não os nós das listas nem seus ponteiros. Ao iniciar, os registros são lidos com `fread` e reinseridos nas listas; assim, os nós e as tabelas hash são reconstruídos em memória.

Se o arquivo `.dat` ainda não existir, o programa tenta importar o arquivo textual legado correspondente (`.txt`). Os arquivos textuais não são apagados. O script SQL continua sendo texto em `data/script.sql`.

A tabela hash usa inicialmente 101 baldes e encadeamento separado para colisões. Mantém índices por código para pessoa, tipo de pet e pet; cada entrada aponta para um nó em memória e não é gravada no disco. A tabela não redimensiona automaticamente, então cadeias podem crescer em bases muito grandes.

Como a gravação binária usa a representação das structs em C, os arquivos destinam-se ao mesmo ambiente/compilação do projeto; não são um formato portátil entre arquiteturas ou versões diferentes das structs.

> **Nota sobre o enunciado:** o PDF marca a data de nascimento como obrigatória, embora alguns exemplos de `INSERT pessoa` a omitam. A implementação segue a marcação de campo obrigatório.
