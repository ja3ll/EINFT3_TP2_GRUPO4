#include "jogo.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int lerQuantidade(void) {
    char linha[128];
    long valor;
    char sobra;

    // Essa é uma estrutura de loop infinito que é interrompido por uma condição.

    for (;;) {
        printf("Quantidade de numeros para cada jogador (maior que zero): ");
        if (fgets(linha, sizeof linha, stdin) == NULL) return 0;
        if (sscanf(linha, " %ld %c", &valor, &sobra) == 1 &&
            valor > 0 && valor <= INT_MAX / 2) return (int)valor;
        puts("Entrada invalida. Digite um inteiro positivo (ate INT_MAX/2).");
    }

    // Terminou aqui
}

int main(void) {
    int n = lerQuantidade();
    if (!n) {
        puts("Nao foi possivel ler a quantidade. Programa encerrado.");
        return EXIT_FAILURE;
    }
    srand((unsigned)time(NULL));

    Pilha *p1 = criar_Pilha(), *p2 = criar_Pilha(), *aux = criar_Pilha();
    if (!p1 || !p2 || !aux) {
        fputs("Erro: falha na alocacao de memoria para criar as pilhas.\n", stderr);
        destruirPilha(p1); destruirPilha(p2); destruirPilha(aux);
        return EXIT_FAILURE;
    }
    if (!preencherPilha(p1, n) || !preencherPilha(p2, n) || !preencherPilha(aux, 2 * n)) {
        fputs("Erro: falha na alocacao de memoria ao preencher as pilhas.\n", stderr);
        destruirPilha(p1); destruirPilha(p2); destruirPilha(aux);
        return EXIT_FAILURE;
    }

    puts("\nPilha inicial do jogador 1 (topo primeiro):"); imprimirPilha(p1);
    puts("Pilha inicial do jogador 2 (topo primeiro):"); imprimirPilha(p2);
    puts("Pilha auxiliar (topo primeiro):"); imprimirPilha(aux);
    puts("\nQue comece o jogo!");

    int rodada = 1;

    while (!pilhaVazia(p1) && !pilhaVazia(p2)) {

        int v1 = consultarTopo(p1), v2 = consultarTopo(p2);
        
        printf("\nRodada %d: jogador 1 = %d, jogador 2 = %d.\n", rodada, v1, v2);
        if (v1 > v2) {
            pop(p2);
            puts("Jogador 1 venceu a comparacao; jogador 2 removeu o seu numero.");
        } else if (v1 < v2) {
            pop(p1);
            puts("Jogador 2 venceu a comparacao; jogador 1 removeu o seu numero.");
        } else {
            puts("Valores iguais: cada jogador retira um numero auxiliar.");
            if (pilhaVazia(aux)) {
                puts("A pilha auxiliar esta vazia; nao ha desempate. Os dois numeros iguais sao removidos.");
                pop(p1); pop(p2);
            } else {
                int a = pop(aux), b = pop(aux);
                if (b < 0) {
                    printf("So havia um numero auxiliar (%d); o desempate nao pode ser realizado. Os dois numeros iguais sao removidos.\n", a);
                    pop(p1); pop(p2);
                } else {
                    printf("Jogador 1 tirou %d e jogador 2 tirou %d.\n", a, b);
                    if (a > b) { push(p1, a); puts("Jogador 1 guarda o maior numero na sua pilha."); }
                    else if (b > a) { push(p2, b); puts("Jogador 2 guarda o maior numero na sua pilha."); }
                    else puts("Os numeros auxiliares tambem empataram; ambos sao descartados.");
                    if (pilhaVazia(p1) || pilhaVazia(p2)) break;
                }
            }
        }
        rodada++;
    }

    if (pilhaVazia(p1) && pilhaVazia(p2)) puts("Empate: os dois jogadores ficaram sem numeros.");
    else if (pilhaVazia(p1)) puts("Jogador 2 venceu! A pilha do jogador 1 ficou vazia.");
    else puts("Jogador 1 venceu! A pilha do jogador 2 ficou vazia.");

    destruirPilha(p1); destruirPilha(p2); destruirPilha(aux);
    return EXIT_SUCCESS;
}
