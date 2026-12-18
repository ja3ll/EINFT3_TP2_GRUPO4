#include "jogo.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int valor;
    struct no *prox;
} No;

struct p {
    No *topo;
};

Pilha *criar_Pilha(void) {
    Pilha *p = malloc(sizeof *p);
    if (p == NULL) return NULL;
    p->topo = NULL;
    return p;
}

int push(Pilha *p, int valor) {
    if (p == NULL) return 0;
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) return 0;
    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
    return 1;
}

int preencherPilha(Pilha *p, int quantidade) {
    if (p == NULL || quantidade < 0) return 0;
    for (int i = 0; i < quantidade; ++i)
        if (!push(p, rand() % 100 + 1)) return 0;
    return 1;
}

int pilhaVazia(const Pilha *p) {
    return p == NULL || p->topo == NULL;
}

int consultarTopo(const Pilha *p) {
    if (pilhaVazia(p)) return -1;
    return p->topo->valor;
}

int pop(Pilha *p) {
    if (pilhaVazia(p)) return -1;
    No *removido = p->topo;
    int valor = removido->valor;
    p->topo = removido->prox;
    free(removido);
    return valor;
}

void imprimirPilha(const Pilha *p) {
    if (pilhaVazia(p)) {
        puts("(vazia)");
        return;
    }
    for (const No *atual = p->topo; atual != NULL; atual = atual->prox)
        printf("%d\n", atual->valor);
}

void destruirPilha(Pilha *p) {
    if (p == NULL) return;
    while (p->topo != NULL) pop(p);
    free(p);
}
