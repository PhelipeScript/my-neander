# Relatorio do Projeto Neander

Este relatorio descreve a versao atual e funcional do projeto, incluindo parser/lexer, assembler em duas passagens, executor modularizado e testes de ponta a ponta.

## 1. Estrutura Geral do Projeto

O projeto foi organizado em modulos independentes:

- `lexer/`: tokenizacao da linguagem de expressoes.
- `parser/`: analise sintatica e geracao de assembly da máquina Neander.
- `assembler/`: traducao de assembly para arquivo `.mem`.
- `executor/`: simulador da CPU Neander (fetch/decode/execute).
- `shared/` e `types/`: tipos e includes compartilhados.
- `examples/`: arquivos `*.expr` de exemplos

Todos os `Makefile` foram ajustados para compilar com includes da raiz (`-I..`) e para encadear corretamente os modulos.

## 2. Assembler

O assembler em `assembler/assembler.c` funciona em duas passagens.

### 2.1 Primeira passagem

- Le as linhas do arquivo assembly.
- Remove comentarios e separa `label`, `instrucao` e `operando`.
- Monta a tabela de simbolos (`struct Label`) com deteccao de rótulo duplicado.
- Calcula enderecos considerando:
   - 1 byte para instrucoes sem operando.
   - 2 bytes para instrucoes com operando.
   - diretivas `ORG`, `DATA` e `SPACE`.

### 2.2 Segunda passagem

- Relê o arquivo.
- Resolve cada mnemônico para opcode.
- Resolve operandos numericos e labels.
- Gera memoria de 256 bytes.
- Escreve arquivo `.mem` com cabecalho `03 4E 44 52` (NDR) e bytes em pares (baixo + padding `0x00`).

### 2.3 Conjunto suportado

Mnemônicos implementados: `NOP`, `STA`, `LDA`, `ADD`, `OR`, `AND`, `NOT`, `JMP`, `JN`, `JZ`, `HLT`.

Diretivas implementadas: `ORG`, `DATA`, `SPACE`.

## 3. Lexer e Parser

### 3.1 Lexer

O lexer (`lexer/lexer.c`) reconhece:

- identificadores / variaveis
- numeros inteiros
- operadores `=`, `+`, `-`, `*`, `|`, `&`, `~`
- parenteses
- palavras reservadas logicas `OR`, `AND`, `NOT`

Foi incluído um `lexer/main.c` para teste isolado do modulo.

### 3.2 Parser e geracao de assembly

O parser (`parser/parser.c`) faz parse de atribuicoes e expressoes com precedencia:

- `parse_expr_or` -> `parse_expr_and` -> `parse_expr_add` -> `parse_expr_mul` -> `parse_factor`

Operacoes geradas:

- Soma: `ADD`
- Subtracao: complemento de dois (`NOT`, `ADD CONST_1`, `ADD`)
- Multiplicacao: loop por somas sucessivas, usando labels temporarios
- Atribuicao de variaveis: `STA <variavel>`

Otimizacao de memoria aplicada:

- Literais sao registrados como constantes reutilizaveis (`CONST_x`) para evitar duplicacao.
- Variaveis nao sao duplicadas na tabela de simbolos interna.

## 4. Executor 

- `executor/memory_image.h/.c`: abstracao da memoria de 256 bytes.
- `executor/loader.h/.c`: carregamento de `.mem` (cabecalho NDR e formato em pares).
- `executor/cpu.h/.c`: estado da CPU e funcao de passo (`cpu_step`).
- `executor/ui.h/.c`: interface textual interativa no terminal (painel passo a passo).
- `executor/main.c`: CLI, loop de execucao, modos `--trace`, `--step`, `--ui` e limite `--max-steps`.

### 4.1 Registradores e flags simulados

- `AC`, `PC` e `IR`
- flags `N` e `Z`

### 4.2 Ciclo de execucao

Em cada `cpu_step`:

1. Fetch do opcode em `PC`.
2. Decode (le operando quando necessario).
3. Execute da instrucao.
4. Atualizacao de `N` e `Z` para operacoes que alteram `AC`.

Ao final da execucao, o programa imprime estado final da CPU e dump da memoria nao nula.

### 4.3 UI interativa do simulador

No modo interativo (`--step`, com `--ui` habilitado automaticamente), o executor:

- renderiza a interface, espera Enter e so entao executa a proxima instrucao;
- limpa a tela antes de redesenhar o painel (Windows: `cls`, Unix/macOS: `clear`);
- mostra registradores e flags (`PC`, `AC`, `IR`, `N`, `Z`);
- mostra a linha/endereco atual da execucao;
- mostra instrucao atual/proxima e ultima instrucao executada;
- mostra a tabela de mnemônicos e opcodes;
- mostra a memoria decodificada, com destaque da linha corrente (`>>`).


## 5. Makefiles e Integracao

- Makefile raiz compila `lexer`, `assembler`, `parser` e `executor`.
- `clean` chama `clean` de cada submodulo e remove apenas artefatos gerados `*.asm` e `*.mem`.
