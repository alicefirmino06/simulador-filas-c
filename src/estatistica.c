#include <stdlib.h>
#include <math.h>
#include "estatistica.h"

/* Transformada inversa: transforma um uniforme (0,1) em uma exponencial */
double sortear_exponencial(double media) {
    double u = (rand() + 1.0) / (RAND_MAX + 2.0);
    return -media * log(u);
}

static void trocar(double *a, double *b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

void quicksort(double v[], int esq, int dir) {
    if (esq >= dir) return;

    trocar(&v[(esq + dir) / 2], &v[dir]);
    double pivo = v[dir];
    int i = esq - 1;
    for (int j = esq; j < dir; j++) {
        if (v[j] <= pivo) {
            i++;
            trocar(&v[i], &v[j]);
        }
    }
    trocar(&v[i + 1], &v[dir]);

    quicksort(v, esq, i);
    quicksort(v, i + 2, dir);
}

double calcular_media(double v[], int n) {
    double soma = 0.0;
    for (int i = 0; i < n; i++) soma += v[i];
    return soma / n;
}

/* Desvio-padrao amostral (divide por n - 1) */
double calcular_desvio(double v[], int n) {
    if (n < 2) return 0.0;
    double media = calcular_media(v, n);
    double soma = 0.0;
    for (int i = 0; i < n; i++) soma += (v[i] - media) * (v[i] - media);
    return sqrt(soma / (n - 1));
}

/* p entre 0 e 1. O vetor precisa estar ordenado */
double percentil(double v_ordenado[], int n, double p) {
    int posicao = (int) ceil(p * n) - 1;
    if (posicao < 0) posicao = 0;
    return v_ordenado[posicao];
}

/* Formula de Erlang C (fila M/M/c): espera media no longo prazo, em minutos.
   Retorna -1 se a fila for instavel (cresce sem parar) */
double espera_teorica(double chegadas_hora, double media_atendimento, int caixas) {
    double lambda = chegadas_hora / 60.0;
    double mu = 1.0 / media_atendimento;
    double a = lambda / mu;
    double rho = a / caixas;
    if (rho >= 1.0) return -1.0;

    double termo = 1.0, soma = 0.0;
    for (int k = 0; k < caixas; k++) {
        soma += termo;
        termo *= a / (k + 1);
    }
    double ultimo = termo / (1.0 - rho);
    double prob_esperar = ultimo / (soma + ultimo);

    return prob_esperar / (caixas * mu - lambda);
}
