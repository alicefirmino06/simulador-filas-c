#include <stdlib.h>
#include "fila.h"

void iniciar_fila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

/* Insere no fim. Retorna 0 se faltar memoria */
int enfileirar(Fila *f, double chegada, double atendimento) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->chegada = chegada;
    novo->atendimento = atendimento;
    novo->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }
    f->fim = novo;
    f->tamanho++;
    return 1;
}

/* Remove do inicio. Retorna 0 se a fila estiver vazia */
int desenfileirar(Fila *f, double *chegada, double *atendimento) {
    No *aux = f->inicio;
    if (aux == NULL) return 0;

    *chegada = aux->chegada;
    *atendimento = aux->atendimento;

    f->inicio = aux->prox;
    if (f->inicio == NULL) f->fim = NULL;
    f->tamanho--;
    free(aux);
    return 1;
}

void liberar_fila(Fila *f) {
    double a, b;
    while (desenfileirar(f, &a, &b)) {
    }
}
