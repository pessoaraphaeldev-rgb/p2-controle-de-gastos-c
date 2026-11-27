/*
 * ============================================================================
 *  Projeto Prático P2 — Sistema Modular com Persistência em C
 *  Tema 09: Controle de Gastos e Orçamento Pessoal
 * ----------------------------------------------------------------------------
 *  Arquivo   : Despesas.h
 *  Descrição : Interface pública do TAD Despesa. Define a estrutura de dados,
 *              constantes de configuração e protótipos das operações.
  * ============================================================================
 */

#ifndef Despesas_h
#define Despesas_h

#define arquivo_de_despesas "despesas.txt"  /* Arquivo de persistência */
#define MAX 100                             /* Limite superior do vetor de ponteiros */

/**
 * despesa
 * Registro de uma despesa individual.
 *
 * Campos:
 * - codigo: chave primária para busca e validação de duplicatas;
 * - categoria / descricao: metadados descritivos da despesa;
 * - valor: montante monetário (ponto flutuante);
 * - mes / ano: período de referência.
 */
typedef struct {
    int codigo;
    char categoria[50];
    char descricao[100];
    float valor;
    int mes;
    int ano;
} despesa;

/* --------------------------------------------------------------------------
 * Operações do TAD Despesa.
 *
 * Todas as funções recebem o vetor de ponteiros (despesa* vetor[MAX]) como
 * estado mutável do sistema. A alocação é sob demanda (malloc) e a
 * liberação é explícita (free), garantindo controle total sobre o uso de
 * memória dinâmica.
 * -------------------------------------------------------------------------- */

/**
 *        Limpa o stdin até a próxima quebra de linha.
 *        Previne que dados residuais de entradas inválidas contaminem
 *        leituras subsequentes de scanf.
 */
void limpar_buffer(void);

/**
 *        Inicializa o vetor com NULL em todas as posições.
 *        Garante a invariant de "base vazia" antes de qualquer operação.
 */
void iniciar(despesa* vetor[MAX]);

/**
 *        Persistência: lê o arquivo e aloca um registro (malloc) por linha válida.
 *        Se o arquivo não existir, a função retorna silenciosamente (base vazia).
 */
void carregar(despesa* vetor[MAX]);

/**
 *        Cria um novo registro: lê input, valida chave única, aloca e insere.
 *        Busca a primeira posição NULL disponível para inserção.
 */
void cadastro_de_despesas(despesa* vetor[MAX]);

/**
 *        Lista todos os registros não nulos.
 *        Varredura linear com filtragem de posições vazias.
 */
void listar_todos(despesa* vetor[MAX]);

/**
 *        Busca sequencial por código único.
 *        Retorna o primeiro registro correspondente ou mensagem de não encontrado.
 */
void buscar_por_codigo(despesa* vetor[MAX]);

/**
 *        Calcula estatísticas agregadas em uma única passada:
 *        total acumulado, média por despesa e maior valor registrado.
 */
void gerar_relatorio(despesa* vetor[MAX]);

/**
 *        Persistência: serializa o vetor no formato CSV.
 *        Abre em modo "w" (sobrescreve), grava cada registro e fecha o stream.
 */
void salvar(despesa* vetor[MAX]);

/**
 *        Libera toda a memória dinâmica alocada.
 *        Percorre o vetor e aplica free() em cada posição não nula.
 */
void liberar_memoria(despesa* vetor[MAX]);

/**
 *        Remove um registro pelo código.
 *        Fluxo: localiza → free() → desloca elementos subsequentes para compactar
 *        o vetor, evitando buracos (NULL) que quebrariam a lógica de "primeira vaga".
 */
void deletar_por_codigo(despesa* vetor[MAX]);

#endif /* Despesas_h */