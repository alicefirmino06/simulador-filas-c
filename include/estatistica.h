#ifndef ESTATISTICA_H
#define ESTATISTICA_H

double sortear_exponencial(double media);
void quicksort(double v[], int esq, int dir);
double calcular_media(double v[], int n);
double calcular_desvio(double v[], int n);
double percentil(double v_ordenado[], int n, double p);
double espera_teorica(double chegadas_hora, double media_atendimento, int caixas);

#endif
