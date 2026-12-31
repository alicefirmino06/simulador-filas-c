#ifndef SIMULACAO_H
#define SIMULACAO_H

#define MAX_CAIXAS 10
#define FAIXAS 5

typedef struct parametros {
    double chegadas_hora;     /* media de clientes por hora */
    double media_atendimento; /* minutos */
    double limite_espera;     /* minutos */
    int horas;                /* horas de loja aberta */
    int dias;                 /* quantos dias simular */
} Parametros;

typedef struct resultado {
    double espera_media;
    double erro;          /* margem do IC de 95% */
    double p95_dias;      /* espera media de um dia ruim */
    double pct_acima;     /* % de clientes acima do limite */
    double ocupacao;      /* % do tempo que os caixas trabalham */
    int maior_fila;
    int faixas[FAIXAS];
    int total_clientes;
} Resultado;

int simular(Parametros p, int caixas, unsigned int semente, Resultado *r);

#endif
