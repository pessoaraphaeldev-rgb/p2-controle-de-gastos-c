/*
 * ============================================================================
 *  Projeto Prático P2 — Sistema Modular com Persistência em C
 *  Tema 09: Controle de Gastos e Orçamento Pessoal
 * ----------------------------------------------------------------------------
 *  Arquivo   : Despesas.c
 *  Descrição : Implementação das operações do TAD Despesa.
 *              Gerencia alocação dinâmica, persistência e manipulação do
 *              vetor de ponteiros que representa o estado do sistema.
 * ============================================================================
 */

#include <stdio.h>
#include "Despesas.h"
#include <stdlib.h>
#include <string.h>

/**
 *        Descarta caracteres residuais do stdin até a próxima quebra de linha.
 *        Garante que o buffer esteja limpo antes da próxima leitura.
 */
void limpar_buffer(void) {
    while (getchar() != '\n');
}

/**
 *        Inicializa o vetor de ponteiros com NULL.
 *        Estabelece a invariant de "base vazia" no início da execução.
 */
void iniciar(despesa* vetor[MAX]) {
    for (int i = 0; i < MAX; i++) {
        vetor[i] = NULL;
    }
}

/**
 *        Restaura o estado do sistema a partir do arquivo de persistência.
 *
 * Algoritmo:
 *   1. Abre o arquivo em modo leitura ("r"); retorna silenciosamente se inexistente;
 *   2. Lê linha por linha com fgets; ignora linhas em branco;
 *   3. Para cada linha válida, aloca memória (malloc) e faz parse com sscanf;
 *   4. Se o parse falhar, libera a memória alocada e continua;
 *   5. Fecha o stream e imprime o total de registros carregados.
 */
void carregar(despesa* vetor[MAX]) {
    FILE *arq = fopen(arquivo_de_despesas, "r");

    if (arq == NULL) {
        printf("Nenhum arquivo de dados; iniciando vazio.\n");
        return;
    }

    char linha[256];
    int i = 0;

    while (fgets(linha, sizeof(linha), arq) != NULL && i < MAX) {
        if (linha[0] == '\n' || linha[0] == '\0') {
            continue;   /* ignora linhas em branco */
        }

        vetor[i] = malloc(sizeof(despesa));
        if (vetor[i] == NULL) {
            printf("Sem memoria ao carregar!\n");
            break;
        }

        int ok = sscanf(linha, "%d;%49[^;];%99[^;];%f;%d;%d",
                        &vetor[i]->codigo, vetor[i]->categoria,
                        vetor[i]->descricao, &vetor[i]->valor,
                        &vetor[i]->mes, &vetor[i]->ano);

        if (ok == 6) {
            i++;
        } else {
            free(vetor[i]);
            vetor[i] = NULL;
        }
    }

    fclose(arq);
    printf("Carga concluida: %d registro(s) carregado(s).\n", i);
}

/**
 * Cadastra uma nova despesa no vetor.
 *
 * Fluxo do algoritmo:
 *   1. Busca a primeira posição NULL disponível (primeira vaga livre);
 *   2. Valida se o vetor está cheio;
 *   3. Aloca memória para o novo registro;
 *   4. Lê o código e valida unicidade (busca sequencial por duplicata);
 *   5. Se duplicata encontrada, libera a memória alocada e aborta;
 *   6. Lê os demais campos (categoria, descricao, valor, mes, ano);
 *   7. Mes e ano possuem validação de intervalo (1-12 para mês).
 */
void cadastro_de_despesas(despesa* vetor[MAX]) {
    int i = 0;

    /* Encontra a primeira posição vazia */
    while (i < MAX && vetor[i] != NULL) {
        i++;
    }

    if (i == MAX) {
        printf("Vetor Cheio!\n");
        return;
    }

    vetor[i] = malloc(sizeof(despesa));
    if (vetor[i] == NULL) {
        printf("Sem memoria!\n");
        return;
    }

    printf("Digite o codigo:");
    scanf("%d", &vetor[i]->codigo);
    limpar_buffer();

    /* Valida unicidade da chave primária */
    for (int j = 0; j < MAX; j++) {
        if (vetor[j] != NULL && j != i && vetor[j]->codigo == vetor[i]->codigo) {
            printf("ERRO: Codigo %d ja existe! Cadastro cancelado.\n", vetor[i]->codigo);
            free(vetor[i]);
            vetor[i] = NULL;
            return;
        }
    }

    printf("Categoria: ");
    fgets(vetor[i]->categoria, 50, stdin);
    vetor[i]->categoria[strcspn(vetor[i]->categoria, "\n")] = '\0';

    printf("Descricao: ");
    fgets(vetor[i]->descricao, 100, stdin);
    vetor[i]->descricao[strcspn(vetor[i]->descricao, "\n")] = '\0';

    printf("Valor gasto: ");
    scanf("%f", &vetor[i]->valor);
    limpar_buffer();

    do {
        printf("Mes de (1 a 12): ");
        scanf("%d", &vetor[i]->mes);
        limpar_buffer();

        if (vetor[i]->mes < 1 || vetor[i]->mes > 12) {
            printf("Mes invalido!\n");
        }
    } while (vetor[i]->mes < 1 || vetor[i]->mes > 12);

    printf("Ano: ");
    scanf("%d", &vetor[i]->ano);
    limpar_buffer();

    printf("Cadastro efetuado com sucesso\n");
}

/**
 *        Exibe todos os registros não nulos do vetor.
 *        Varredura linear com filtragem de posições vazias.
 */
void listar_todos(despesa* vetor[MAX]) {
    printf("\n--- Lista de Despesas ---\n");
    int encontrou = 0;

    for (int i = 0; i < MAX; i++) {
        if (vetor[i] != NULL) {
            printf("Cod: %d | %s | %s | %02d/%d | R$ %.2f\n",
                   vetor[i]->codigo, vetor[i]->categoria, vetor[i]->descricao,
                   vetor[i]->mes, vetor[i]->ano, vetor[i]->valor);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nenhuma despesa cadastrada.\n");
    }
}

/**
 *        Busca um registro pelo código único.
 *        Retorna detalhes do registro na primeira ocorrência ou mensagem de não encontrado.
 */
void buscar_por_codigo(despesa* vetor[MAX]) {
    int codigo;
    printf("Digite o codigo da despesa: ");
    scanf("%d", &codigo);
    limpar_buffer();

    for (int i = 0; i < MAX; i++) {
        if (vetor[i] != NULL && vetor[i]->codigo == codigo) {
            printf("\n === Relatorio Detalhado === \n");
            printf("Codigo: %d\n", vetor[i]->codigo);
            printf("Categoria: %s\n", vetor[i]->categoria);
            printf("Descricao : %s\n", vetor[i]->descricao);
            printf("Valor: %.2lf\n", vetor[i]->valor);
            printf("Data: %2d/ %d\n", vetor[i]->mes, vetor[i]->ano);
            return;
        }
    }

    printf("Despesa de codigo %d nao encontrada.\n", codigo);
}

/**
 *       Calcula estatísticas agregadas em uma única passada pelo vetor.
 *
 * Métricas calculadas:
 *   - Total acumulado de todas as despesas;
 *   - Média por despesa (total / quantidade);
 *   - Maior valor registrado e respectivo código.
 */
void gerar_relatorio(despesa* vetor[MAX]) {
    float total = 0;
    float maior_despesa = 0;
    int cod_maior = 0;
    int verdadeiro = 0;
    int qtd = 0;

    for (int i = 0; i < MAX; i++) {
        if (vetor[i] != NULL) {
            total += vetor[i]->valor;
            qtd++;
            if (vetor[i]->valor > maior_despesa) {
                maior_despesa = vetor[i]->valor;
                cod_maior = vetor[i]->codigo;
            }
            verdadeiro = 1;
        }
    }

    printf("\n=== Relatorio de gastos ===\n");
    if (verdadeiro == 0) {
        printf("Nenhuma despesa para calcular:\n");
    } else {
        printf("Total acumulado: %.2lf \n", total);
        printf("Media por despesa: R$ %.2f\n", total / qtd);
        printf("Codigo %d e despesa com maior valor: %.2lf \n", cod_maior, maior_despesa);
    }
}

/**
 *       Remove um registro pelo código.
 *
 * Algoritmo:
 *   1. Busca sequencial pelo código;
 *   2. Se encontrado, libera a memória (free) e marca a posição como NULL;
 *   3. Desloca os elementos subsequentes para a esquerda para compactar o vetor,
 *      evitando buracos (NULL) que quebrariam a lógica de "primeira vaga livre".
 */
void deletar_por_codigo(despesa* vetor[MAX]) {
    int codigo;
    printf("Digite o codigo da despesa para deletar: ");
    scanf("%d", &codigo);
    limpar_buffer();

    for (int i = 0; i < MAX; i++) {
        if (vetor[i] != NULL && vetor[i]->codigo == codigo) {
            printf("Despesa %d encontrada e removida!\n", codigo);
            free(vetor[i]);
            vetor[i] = NULL;

            /* Compacta o vetor deslocando elementos subsequentes */
            for (int j = i; j < MAX - 1; j++) {
                vetor[j] = vetor[j + 1];
            }
            vetor[MAX - 1] = NULL;

            return;
        }
    }

    printf("Codigo %d nao encontrado.\n", codigo);
}

/**
 *        Persiste o estado atual do vetor no arquivo de texto.
 *
 * Serializa cada registro não nulo no formato CSV (separado por ponto-e-vírgula).
 * O arquivo é aberto em modo "w" (sobrescreve o conteúdo anterior).
 */
void salvar(despesa* vetor[MAX]) {
    FILE *arq = fopen(arquivo_de_despesas, "w");
    if (arq == NULL) {
        printf("Erro ao abrir arquivo para salvar.\n");
        return;
    }

    for (int i = 0; i < MAX; i++) {
        if (vetor[i] != NULL) {
            fprintf(arq, "%d;%s;%s;%.2f;%d;%d\n",
                    vetor[i]->codigo, vetor[i]->categoria, vetor[i]->descricao,
                    vetor[i]->valor, vetor[i]->mes, vetor[i]->ano);
        }
    }

    fclose(arq);
    printf("Dados salvos com sucesso!\n");
}

/**
 *        Libera toda a memória dinâmica alocada pelo TAD.
 *        Percorre o vetor e aplica free() em cada posição não nula.
 */
void liberar_memoria(despesa* vetor[MAX]) {
    int i;
    for (i = 0; i < MAX; i++) {
        if (vetor[i] != NULL) {
            free(vetor[i]);
            vetor[i] = NULL;
        }
    }
}
