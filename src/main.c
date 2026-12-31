#include <stdio.h>
#include <time.h>
#include "simulacao.h"
#include "estatistica.h"

/* Le um numero e repete ate estar dentro do intervalo */
static double ler_numero(const char *mensagem, double min, double max) {
    double x;
    while (1) {
        printf("%s: ", mensagem);
        int leu = scanf("%lf", &x);
        if (leu == EOF) return min;

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        if (leu == 1 && x >= min && x <= max) return x;
        printf("Valor invalido! Digite entre %g e %g.\n", min, max);
    }
}

static void ler_parametros(Parametros *p) {
    printf("\n--- Cenario da Loja ---\n");
    p->chegadas_hora = ler_numero("Clientes por hora (1 a 200)", 1, 200);
    p->media_atendimento = ler_numero("Minutos por atendimento (0.5 a 30)", 0.5, 30);
    p->horas = (int) ler_numero("Horas de loja aberta (1 a 24)", 1, 24);
    p->limite_espera = ler_numero("Espera aceitavel em minutos (0 a 60)", 0, 60);
    p->dias = (int) ler_numero("Dias a simular (30 a 5000)", 30, 5000);
}

static void comparar_caixas(Parametros p, unsigned int semente) {
    int recomendado = 0;

    printf("\ncaixas | espera (min) IC 95%% | teoria | dia ruim | %% acima | ocupacao | maior fila\n");
    for (int c = 1; c <= MAX_CAIXAS; c++) {
        Resultado r;
        if (!simular(p, c, semente, &r)) {
            printf("Erro de memoria!\n");
            return;
        }

        double teoria = espera_teorica(p.chegadas_hora, p.media_atendimento, c);

        printf("%6d | %8.2f +/- %-6.2f | ", c, r.espera_media, r.erro);
        if (teoria < 0) printf("  ---  |");
        else printf("%6.2f |", teoria);
        printf(" %8.2f | %6.1f%% | %7.1f%% | %d\n",
               r.p95_dias, r.pct_acima, r.ocupacao, r.maior_fila);

        if (recomendado == 0 && r.pct_acima <= 10.0) recomendado = c;
    }

    if (recomendado > 0) {
        printf("\nRecomendacao: %d caixa(s). E o menor numero em que pelo menos\n", recomendado);
        printf("90%% dos clientes esperam no maximo %g minuto(s).\n", p.limite_espera);
    } else {
        printf("\nNem %d caixas atingem a meta de 90%% dos clientes.\n", MAX_CAIXAS);
    }
}

static void imprimir_barra(const char *rotulo, int qtd, int total) {
    double pct = (total > 0) ? 100.0 * qtd / total : 0.0;
    printf("%-14s: ", rotulo);
    for (int i = 0; i < (int) (pct / 2 + 0.5); i++) printf("#");
    printf(" %.1f%%\n", pct);
}

static void detalhar_cenario(Parametros p, unsigned int semente) {
    int c = (int) ler_numero("Quantos caixas (1 a 10)", 1, MAX_CAIXAS);
    Resultado r;
    if (!simular(p, c, semente, &r)) {
        printf("Erro de memoria!\n");
        return;
    }

    printf("\n--- Tempo de espera com %d caixa(s) ---\n", c);
    imprimir_barra("Sem espera", r.faixas[0], r.total_clientes);
    imprimir_barra("Ate 2 min", r.faixas[1], r.total_clientes);
    imprimir_barra("2 a 5 min", r.faixas[2], r.total_clientes);
    imprimir_barra("5 a 10 min", r.faixas[3], r.total_clientes);
    imprimir_barra("Mais de 10 min", r.faixas[4], r.total_clientes);
    printf("Clientes simulados: %d\n", r.total_clientes);
}

int main(void) {
    /* Cenario inicial, para testar sem digitar nada */
    Parametros p = {50, 4, 5, 8, 1000};
    unsigned int semente = (unsigned int) time(NULL);
    int opcao;

    do {
        printf("\n===== SIMULADOR DE FILA DA LOJA =====\n");
        printf("Cenario: %g clientes/h, %g min por atendimento, %d h, %d dias\n",
               p.chegadas_hora, p.media_atendimento, p.horas, p.dias);
        printf("1. Mudar cenario\n");
        printf("2. Quantos caixas abrir?\n");
        printf("3. Histograma de espera\n");
        printf("0. Sair\n");
        opcao = (int) ler_numero("Escolha", 0, 3);

        switch (opcao) {
            case 1: ler_parametros(&p); break;
            case 2: comparar_caixas(p, semente); break;
            case 3: detalhar_cenario(p, semente); break;
            case 0: printf("Saindo\n"); break;
        }
    } while (opcao != 0);

    return 0;
}
