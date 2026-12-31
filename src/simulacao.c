#include <stdlib.h>
#include <math.h>
#include "simulacao.h"
#include "fila.h"
#include "estatistica.h"

#define NUNCA 1e18   /* caixa livre ou loja fechada */

/* Guarda a espera de um cliente nos contadores */
static void registrar_espera(Resultado *r, double espera, double limite,
                             int *acima) {
    r->total_clientes++;
    if (espera > limite) (*acima)++;

    if (espera < 0.001) r->faixas[0]++;       /* nao esperou */
    else if (espera <= 2) r->faixas[1]++;
    else if (espera <= 5) r->faixas[2]++;
    else if (espera <= 10) r->faixas[3]++;
    else r->faixas[4]++;
}

/* Simula um dia e devolve a espera media dos clientes desse dia */
static int simular_dia(Parametros p, int caixas, Resultado *r, int *acima,
                       double *trabalhado, double *aberto, double *media_dia) {
    double livre_em[MAX_CAIXAS];
    for (int i = 0; i < caixas; i++) livre_em[i] = NUNCA;

    Fila fila;
    iniciar_fila(&fila);

    double intervalo = 60.0 / p.chegadas_hora;
    double fechamento = p.horas * 60.0;
    double chegada = sortear_exponencial(intervalo);
    double agora = 0.0, soma_espera = 0.0;
    int atendidos = 0;

    if (chegada > fechamento) chegada = NUNCA;

    while (1) {
        /* Qual caixa termina primeiro? E qual esta livre? */
        int proximo = 0, livre = -1;
        for (int i = 0; i < caixas; i++) {
            if (livre_em[i] < livre_em[proximo]) proximo = i;
            if (livre_em[i] == NUNCA) livre = i;
        }

        if (chegada == NUNCA && livre_em[proximo] == NUNCA) break;

        if (chegada < livre_em[proximo]) {
            /* Evento: chegou um cliente */
            agora = chegada;
            double duracao = sortear_exponencial(p.media_atendimento);
            *trabalhado += duracao;

            if (livre >= 0) {
                livre_em[livre] = agora + duracao;
                registrar_espera(r, 0.0, p.limite_espera, acima);
                atendidos++;
            } else {
                if (!enfileirar(&fila, agora, duracao)) {
                    liberar_fila(&fila);
                    return 0;
                }
                if (fila.tamanho > r->maior_fila) r->maior_fila = fila.tamanho;
            }

            chegada = agora + sortear_exponencial(intervalo);
            if (chegada > fechamento) chegada = NUNCA;
        } else {
            /* Evento: um caixa terminou um atendimento */
            agora = livre_em[proximo];
            double chegou, duracao;

            if (desenfileirar(&fila, &chegou, &duracao)) {
                livre_em[proximo] = agora + duracao;
                registrar_espera(r, agora - chegou, p.limite_espera, acima);
                soma_espera += agora - chegou;
                atendidos++;
            } else {
                livre_em[proximo] = NUNCA;
            }
        }
    }

    /* Os caixas ficam ate o ultimo cliente sair */
    *aberto += (agora > fechamento) ? agora : fechamento;
    *media_dia = (atendidos > 0) ? soma_espera / atendidos : 0.0;
    return 1;
}

int simular(Parametros p, int caixas, unsigned int semente, Resultado *r) {
    Resultado zerado = {0};
    *r = zerado;

    double *medias = (double*) malloc(p.dias * sizeof(double));
    if (medias == NULL) return 0;

    /* Mesma semente: todos os cenarios recebem os mesmos clientes */
    srand(semente);

    int acima = 0;
    double trabalhado = 0.0, aberto = 0.0;

    for (int d = 0; d < p.dias; d++) {
        if (!simular_dia(p, caixas, r, &acima, &trabalhado, &aberto,
                         &medias[d])) {
            free(medias);
            return 0;
        }
    }

    r->espera_media = calcular_media(medias, p.dias);
    r->erro = 1.96 * calcular_desvio(medias, p.dias) / sqrt(p.dias);

    quicksort(medias, 0, p.dias - 1);
    r->p95_dias = percentil(medias, p.dias, 0.95);

    if (r->total_clientes > 0) {
        r->pct_acima = 100.0 * acima / r->total_clientes;
    }
    r->ocupacao = 100.0 * trabalhado / (aberto * caixas);

    free(medias);
    return 1;
}
