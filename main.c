/*
 * ============================================================================
 *  Projeto Prático P2 — Sistema Modular com Persistência em C
 *  Tema 09: Controle de Gastos e Orçamento Pessoal
 * ----------------------------------------------------------------------------
 *  Arquivo   : main.c
 *  Descrição : Ponto de entrada da aplicação. Responsável por orquestrar o
 *              fluxo do programa: inicialização do TAD, carga dos dados
 *              persistidos, laço principal do menu e encerramento seguro.
 * ============================================================================
 */

#include <stdio.h>
#include "Despesas.h"   /* Interface do TAD Despesa (struct, constantes e protótipos) */

int main(void) {
    despesa * vetor[MAX];   /* Base em memória: vetor de ponteiros (alocação sob demanda) */
    int opcao;

    iniciar(vetor);     /* todas as posições NULL antes de qualquer malloc */
    carregar(vetor);    /* estado inicial vem do arquivo; ausente => base vazia */

    /* Menu orientado por decisão: lê opção → despacha rotina do TAD → repete
       até a condição de parada (opção 6). O estado vive apenas no vetor. */
    do {
        printf("\n======Controle de gastos======\n");
        printf("1 - Cadastro de despesas\n");
        printf("2 - Listar todos\n");
        printf("3 - Buscar por codigo\n");
        printf("4 - Relatorio\n");
        printf("5 - Deletar despesa\n");
        printf("6 - Salvar e Sair\n");
        printf("Digite a opcao: \n");
        scanf("%d", &opcao);
        limpar_buffer();    /* consome resíduos do buffer: entrada inválida não contamina a próxima leitura */

        switch (opcao) {
            case 1:
                cadastro_de_despesas(vetor);    /* busca vaga livre → valida código → aloca */
                break;

            case 2:
                listar_todos(vetor);            /* varredura linear, ignora NULL */
                break;

            case 3:
                buscar_por_codigo(vetor);       /* busca sequencial pela chave única */
                break;

            case 4:
                gerar_relatorio(vetor);         /* agregação em uma única passada: soma, contagem, máximo */
                break;
            
            case 5:
                deletar_por_codigo(vetor);      /* localiza → free() → desloca para compactar o vetor */
                break;    

            case 6:
                salvar(vetor);                  /* serializa o estado antes de destruir a memória */
                liberar_memoria(vetor);         /* ordem correta: persistir primeiro, liberar depois */
                printf("Finalizando...\n");
                break;

            default: printf("Opcao invalida!\n");   /* ramificação de exceção: mantém o laço ativo */
        }
    } while (opcao != 6);   /* controla o término do laço */

    return 0;
}
