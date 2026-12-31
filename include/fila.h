#ifndef FILA_H
#define FILA_H

/* Cliente esperando na fila (lista encadeada) */
typedef struct no {
    double chegada;      /* minuto em que chegou */
    double atendimento;  /* minutos que o atendimento vai durar */
    struct no *prox;
} No;

typedef struct fila {
    No *inicio;
    No *fim;
    int tamanho;
} Fila;

void iniciar_fila(Fila *f);
int enfileirar(Fila *f, double chegada, double atendimento);
int desenfileirar(Fila *f, double *chegada, double *atendimento);
void liberar_fila(Fila *f);

#endif
