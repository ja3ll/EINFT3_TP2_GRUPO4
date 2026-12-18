
#ifndef JOGO_H
#define JOGO_H

typedef struct p Pilha;


Pilha *criar_Pilha(void);
void destruirPilha(Pilha *p);


int push(Pilha *p, int valor);
int pop(Pilha *p);
int consultarTopo(const Pilha *p);
int pilhaVazia(const Pilha *p);


int preencherPilha(Pilha *p, int quantidade);
void imprimirPilha(const Pilha *p);

#endif
