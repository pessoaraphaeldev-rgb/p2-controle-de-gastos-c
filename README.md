# 💰 Projeto Prático P2 — Sistema Modular com Persistência em C

**Tema 09 — Controle de Gastos e Orçamento Pessoal (`despesa`)**

Aplicação de console em linguagem C, organizada em módulos (TAD), com gerenciamento de memória dinâmica e persistência de dados em arquivo texto.

---

## 1. Identificação da Dupla e Contexto Acadêmico

| Item | Informação |
|---|---|
| **Instituição** | FATEC Mogi Mirim — Arthur de Azevedo |
| **Curso / Turma** | 2º Semestre de Análise e Desenvolvimento de Sistemas (ADS) — Manhã |
| **Disciplina** | Linguagem de Programação |
| **Professor** | Prof. Me. Marcos Roberto de Moraes (Maromo) |
| **Atividade** | Projeto Prático P2: Sistema Modular com Persistência em C |
| **Tema Escolhido** | Tema 09 — Controle de Gastos e Orçamento Pessoal (`despesa`) |

### 👥 Integrantes

- Raphael Fabricio Pessoa
- José Augusto G. Lopes Júnior

---

## 2. Motivo da Escolha do Tema

Escolhemos o **Tema 09 (Controle de Gastos e Orçamento Pessoal)** porque o controle financeiro é um assunto próximo da realidade e uma necessidade (e dor) latente no dia a dia de ambos. Como somos pais de família, sabemos na prática o quanto é importante — e desafiador — manter as finanças organizadas e saudáveis. Desenvolver uma ferramenta para registrar e acompanhar despesas nos permitiu unir o aprendizado da disciplina a um problema real.

---

## 3. Modelagem do Problema, Arquitetura e Melhorias Implementadas

### 3.1 Estrutura Modular (TAD) e Organização de Arquivos

O problema foi modelado como um **Tipo Abstrato de Dados (TAD)** de despesas, separando interface (`.h`), implementação (`.c`) e programa principal (`main.c`).

```
.
├── Despesas.h      # Interface do TAD
├── Despesas.c      # Implementação do TAD
├── main.c          # Programa principal (menu)
├── CMakeLists.txt  # Configuração de build do CMake (usado pelo CLion)
└── despesas.txt    # Arquivo de persistência (gerado/lido pela aplicação)
```

| Arquivo | Responsabilidade |
|---|---|
| **`Despesas.h`** | Define a constante `MAX` (100), o nome do arquivo de persistência (`despesas.txt`), a `struct` `despesa` (`codigo`, `categoria`, `descricao`, `valor`, `mes`, `ano`) e os protótipos das funções do TAD. |
| **`Despesas.c`** | Implementa as operações do TAD: controle de memória dinâmica, validação de duplicidade de código, compactação do vetor e persistência em arquivo texto formatado com `;` (`fopen` nos modos `"r"` e `"w"`, `fgets`, `sscanf`, `fprintf` e `fclose`). |
| **`main.c`** | Inicializa o vetor com `NULL`, realiza a carga inicial dos dados, exibe o menu interativo (`do..while` + `switch-case`) e faz o encerramento seguro, salvando os dados e liberando a memória. |
| **`despesas.txt`** | Arquivo de persistência gerado e lido pela aplicação, com um registro por linha e campos separados por `;`. |

### 3.2 Gerenciamento de Memória

- Utilizamos um **vetor de ponteiros** `despesa* vetor[MAX]`, inicializado com `NULL` em todas as posições.
- A **alocação é feita sob demanda** com `malloc(sizeof(despesa))`, apenas para registros válidos.
- Antes do encerramento, toda a memória é **liberada com `free()`**, evitando vazamentos.

### 3.3 Divisão de Tarefas da Dupla

| Responsável | Atividades |
|---|---|
| **Augusto** | Arquitetura Modular e TAD, Funcionalidades do Menu de Console, Persistência em Arquivo Texto |
| **Augusto / Raphael** | Gerenciamento de Memória (Vetor de Ponteiros), Documentação e Comentários Técnicos |
| **Raphael** | Exclusão de Registros (`deletar_por_codigo`), Tratamento Robusto de Entrada (`limpar_buffer`), Relatório Estatístico Ampliado (`gerar_relatorio`) |
| **Augusto e Raphael** | Revisão de Código e Testes |

### 3.4 Melhorias e Robustez Implementadas

#### 🗑️ Exclusão de Registros — `deletar_por_codigo`
- Busca sequencial pelo código informado.
- Executa `free()` no registro removido e marca a posição como `NULL`.
- Realiza a **compactação do vetor**, deslocando os elementos seguintes à esquerda. Isso evita "buracos" que prejudicariam a busca pela primeira vaga livre no cadastro.

#### 🧹 Tratamento Robusto de Entrada — `limpar_buffer`
- Substitui o uso isolado de `getchar()`, descartando os caracteres residuais do `stdin` até encontrar `\n`.
- Evita que entradas inválidas como `"5a"` corrompam as leituras seguintes.

#### 📊 Relatório Estatístico Ampliado — `gerar_relatorio`
- Calcula, em uma **única passada** pelo vetor:
  - total acumulado das despesas;
  - média por despesa;
  - maior despesa (com seu respectivo código).

#### 🛡️ Segurança e Testes
- Validação de retornos `NULL` em `fopen` e `malloc`.
- Verificação de **código duplicado** no cadastro.
- Validação de **mês** (1 a 12).
- Testes de carga com **arquivo inexistente vs. existente**.
- Testes de **persistência entre execuções**.

---

## 4. Instruções de Compilação e Execução

### 🖥️ Ambientes utilizados pela dupla

| Integrante | Ambiente |
|---|---|
| **Augusto** | CLion |
| **Raphael** | VS Code em ambiente Linux / WSL com `gcc` |

### ⚙️ Compilação via terminal (`gcc`)

```bash
gcc main.c Despesas.c -o programa
```

### ▶️ Execução

```bash
./programa
```

No Windows (sem WSL), o executável gerado pode ser iniciado com `programa.exe`.

> **Observação:** execute o programa a partir da pasta onde está o `despesas.txt`. Se o arquivo não existir, ele será criado automaticamente ao salvar os dados no encerramento.

### 🧩 Compilação e execução via CLion (`CMakeLists.txt`)

O CLion utiliza o **CMake** para compilar o projeto. Para rodar por ele:

1. Abra a pasta do projeto no CLion (**File → Open**) e, se solicitado, confirme **Load CMake Project**.
2. Verifique se o `CMakeLists.txt` lista os dois arquivos-fonte, por exemplo:

   ```cmake
   cmake_minimum_required(VERSION 3.10)
   project(programa C)

   set(CMAKE_C_STANDARD 99)

   add_executable(programa main.c Despesas.c Despesas.h)
   ```

3. Selecione a configuração `programa` na barra superior e clique em **Run** (▶️) ou use `Shift + F10`.

> **Atenção ao diretório de trabalho:** por padrão, o CLion executa o programa dentro da pasta de build (`cmake-build-debug`). Como o `despesas.txt` é lido e gravado com caminho relativo, é preciso ajustar o **Working directory** em **Run → Edit Configurations** para a raiz do projeto. Caso contrário, o programa criará outro `despesas.txt` na pasta de build e os dados salvos não serão encontrados na próxima execução.

### 📌 Requisitos

- Compilador `gcc` (ou compatível com C99 ou superior).
- Os arquivos `main.c`, `Despesas.c` e `Despesas.h` devem estar na mesma pasta.

---

<p align="center">FATEC Mogi Mirim — Arthur de Azevedo · ADS · 2º Semestre · Manhã</p>
# p2-controle-de-gastos-c
# p2-controle-de-gastos-c
