# 🧮 Notação Polonesa — Implementação em C++

Implementação em console de um analisador e calculador de expressões matemáticas em **Notação Polonesa**, desenvolvida em **C++** como trabalho avaliativo da disciplina de **Estrutura de Dados** no curso de **Ciência da Computação**.

## 🎯 Objetivo Técnico
O projeto consolida os fundamentos de **Tipos Abstratos de Dados (TADs)** e gerenciamento de memória, aplicando estruturas lineares do tipo **Pilha (LIFO)** e **Fila (FIFO)** em duas abordagens distintas: **alocação estática** (baseada em vetores) e **alocação dinâmica** (encadeada por meio de ponteiros). A aplicação resolve a análise de precedência de operadores e o processamento sequencial de expressões aritméticas sem ambiguidades.

## 🛠️ Funcionalidades e Recursos Técnicos
* **Manipulação de Expressões Aritméticas:** Leitura, validação e processamento de expressões matemáticas em notação polonesa (pós-fixa / infixa).
* **Estruturas de Dados Modulares:** Implementação independente de **Pilhas** e **Filas** em arquivos de cabeçalho (`.hpp`), permitindo alternar ou comparar o comportamento entre estruturas estáticas e dinâmicas.
* **Gerenciamento de Memória:** Uso de alocação sequencial em memória contígua nas versões estáticas e alocação dinâmica sob demanda (com controle de ponteiros e liberação de nós) nas versões dinâmicas.
* **Avaliação em Tempo Linear:** Resolução das operações aritméticas com complexidade O(1) nas operações fundamentais de inserção e remoção (`push`, `pop`, `enqueue`, `dequeue`).

## 📂 Estrutura de Arquivos
* `main.cpp`: Código-fonte principal contendo a interface em terminal, leitura das expressões e lógica de processamento/avaliação.
* `PilhaEstatica.hpp`: Definição e implementação da estrutura de **Pilha** utilizando alocação estática (vetor).
* `PilhaDinamica.hpp`: Definição e implementação da estrutura de **Pilha** utilizando alocação dinâmica (encadeada com ponteiros).
* `FilaEstatica.hpp`: Definição e implementação da estrutura de **Fila** utilizando alocação estática.
* `FilaDinamica.hpp`: Definição e implementação da estrutura de **Fila** utilizando alocação dinâmica (encadeada com ponteiros).

## ⚠️ Requisitos e Execução

> **Importante:** Certifique-se de que todos os arquivos de cabeçalho (`.hpp`) estejam no **mesmo diretório** do arquivo `main.cpp` no momento da compilação.

### Via Terminal (GCC / MinGW)
1. Clone este repositório:
   ```bash
   git clone https://github.com
   ```
2. Acesse o diretório do projeto:
   ```bash
   cd notacao-polonesa
   ```
3. Compile o código e execute:
   ```bash
   g++ main.cpp -o notacao-polonesa.exe
   ./notacao-polonesa.exe
   ```

### Via IDE (Code::Blocks / Dev-C++ / VS Code)
1. Abra o arquivo `main.cpp` na sua IDE (ou crie um projeto incluindo todos os arquivos `.hpp` da pasta).
2. Certifique-se de que `PilhaEstatica.hpp`, `PilhaDinamica.hpp`, `FilaEstatica.hpp` e `FilaDinamica.hpp` estão na mesma pasta que `main.cpp`.
3. Compile e execute o programa pelo terminal integrado da IDE.
