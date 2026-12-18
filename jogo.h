#ifndef JOGO_H
#define JOGO_H

typedef struct p Pilha;

Pilha *criar_Pilha(void);
int preencherPilha(Pilha *p, int quantidade);
int push(Pilha *p, int valor);
int pop(Pilha *p);
int consultarTopo(const Pilha *p);
int pilhaVazia(const Pilha *p);
void imprimirPilha(const Pilha *p);
void destruirPilha(Pilha *p);

#endif
