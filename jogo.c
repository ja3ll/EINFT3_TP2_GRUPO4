#include "jogo.h";
#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int valor;
    struct no *prox;
}No;

typedef struct P{
    struct no *topo;
}Pilha;

No *criar_No(int valor){
    No *novo = malloc(sizeof(No));

    if (novo == NULL) return NULL;

    novo->valor = valor;
    return novo;
}

Pilha *criar_Pilha() {
    Pilha *P = malloc(sizeof(Pilha));

    if (P == NULL) return NULL;

    P->topo = NULL;
    return P;
}

Pilha *push(Pilha *P, int valor){
    if (P == NULL) return NULL;

    No *elem = criar_No(valor);  // criando o novo no
    if (elem == NULL) return P;

    //colocando o No na pilha
    elem->prox = P->topo;
    P->topo = elem;

    return P;
}

int pop(Pilha *P){
    if (P == NULL || P->topo == NULL) return -1;

    // guardando o valor para o poder retornar
    No *m = P->topo;
    int t = P->topo->valor;

    P->topo = P->topo->prox;
    free(m);

    return t;
}


