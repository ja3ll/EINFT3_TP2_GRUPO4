
#include "jogo.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


static int lerQuantidade(void) {

    char linha[128];
    long valor;
    char sobra;

    for (;;) {

        printf("Quantidade de numeros para cada jogador: ");

        if (fgets(linha, sizeof linha, stdin) == NULL)
            return 0;

        if (sscanf(linha, " %ld %c", &valor, &sobra) == 1 &&
            valor > 0 && valor <= INT_MAX / 2) {

            return (int)valor;
        }

        puts("Entrada invalida. Tente novamente.");
    }
}


static void mostrarEstado(Pilha *p1, Pilha *p2, Pilha *aux) {

    puts("\n==============================================");
    puts("              ESTADO ATUAL DO JOGO");
    puts("==============================================");

    puts("\n>>> PILHA DO JOGADOR 1");
    imprimirPilha(p1);

    puts("\n>>> PILHA DO JOGADOR 2");
    imprimirPilha(p2);

    puts("\n>>> PILHA AUXILIAR");
    imprimirPilha(aux);

    puts("\n==============================================");
}

/* Libertar todas as pilhas */
static void libertarMemoria(Pilha *p1, Pilha *p2, Pilha *aux) {

    destruirPilha(p1);
    destruirPilha(p2);
    destruirPilha(aux);
}

int main(void) {

    int n = lerQuantidade();

    if (n == 0) {
        puts("Programa encerrado.");
        return EXIT_FAILURE;
    }

    
    srand((unsigned)time(NULL));

    
    Pilha *p1 = criar_Pilha();
    Pilha *p2 = criar_Pilha();
    Pilha *aux = criar_Pilha();

    if (p1 == NULL || p2 == NULL || aux == NULL) {

        puts("Erro ao criar as pilhas.");

        libertarMemoria(p1, p2, aux);

        return EXIT_FAILURE;
    }

    
    if (!preencherPilha(p1, n) ||
        !preencherPilha(p2, n) ||
        !preencherPilha(aux, 2 * n)) {

        puts("Erro ao preencher as pilhas.");

        libertarMemoria(p1, p2, aux);

        return EXIT_FAILURE;
    }

    puts("\n\n##############################################");
    puts("               JOGO DAS PILHAS");
    puts("##############################################");

    puts("\nPILHAS INICIAIS:");

    mostrarEstado(p1, p2, aux);

    int rodada = 1;

    /* Inicio das rodadas */
    while (!pilhaVazia(p1) && !pilhaVazia(p2)) {

        printf("\n\n");
        puts("##############################################");
        printf("                  RODADA %d\n", rodada);
        puts("##############################################");

        /* Consultar os topos */
        int v1 = consultarTopo(p1);
        int v2 = consultarTopo(p2);

        printf("\nJogador 1: %d\n", v1);
        printf("Jogador 2: %d\n", v2);

        puts("\n--------------- RESULTADO ----------------");

        if (v1 > v2) {

            puts("Vencedor da comparacao: JOGADOR 1");

            pop(p2);

            puts("Jogador 2 removeu o seu elemento.");

        } else if (v1 < v2) {

            puts("Vencedor da comparacao: JOGADOR 2");

            pop(p1);

            puts("Jogador 1 removeu o seu elemento.");

        } else {

            puts("EMPATE!");

            
            if (pilhaVazia(aux)) {

                puts("Pilha auxiliar vazia.");
                puts("Os dois elementos empatados serao removidos.");

                pop(p1);
                pop(p2);

            } else {

                int a = pop(aux);

                if (pilhaVazia(aux)) {

                    printf("Apenas um elemento auxiliar disponivel: %d\n", a);

                    puts("Desempate impossivel.");

                    pop(p1);
                    pop(p2);

                } else {

                    int b = pop(aux);

                    printf("\nDesempate:\n");
                    printf("Jogador 1 retirou: %d\n", a);
                    printf("Jogador 2 retirou: %d\n", b);

                    
                    pop(p1);
                    pop(p2);

                    if (a > b) {

                        if (!push(p1, a)) {

                            puts("Erro ao inserir na pilha do jogador 1.");

                            libertarMemoria(p1, p2, aux);

                            return EXIT_FAILURE;
                        }

                        puts("\nJogador 1 venceu o desempate!");
                        puts("O maior numero foi guardado na sua pilha.");

                    } else if (b > a) {

                        if (!push(p2, b)) {

                            puts("Erro ao inserir na pilha do jogador 2.");

                            libertarMemoria(p1, p2, aux);

                            return EXIT_FAILURE;
                        }

                        puts("\nJogador 2 venceu o desempate!");
                        puts("O maior numero foi guardado na sua pilha.");

                    } else {

                        puts("\nOs numeros auxiliares tambem empataram.");
                        puts("Ambos foram descartados.");
                    }
                }
            }
        }

        
        mostrarEstado(p1, p2, aux);

        rodada++;
    }

    
    puts("\n\n##############################################");
    puts("                RESULTADO FINAL");
    puts("##############################################");

    if (pilhaVazia(p1) && pilhaVazia(p2)) {

        puts("EMPATE! Ambos os jogadores ficaram sem numeros.");

    } else if (pilhaVazia(p1)) {

        puts("JOGADOR 2 VENCEU!");

    } else {

        puts("JOGADOR 1 VENCEU!");
    }

    
    mostrarEstado(p1, p2, aux);

    
    libertarMemoria(p1, p2, aux);

    return EXIT_SUCCESS;
}
