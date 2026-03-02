#include <stdio.h>
#include "funcao.h"

#include <stdlib.h>

#include "utils.h"

// Avaliação de um indivíduo
float eval_individual(int sol[], struct info d, double dist[][MAX_OBJ], int *valid)
{
    int i, j, count = 0;
    double soma = 0.0;
    // Conta quantos pontos foram escolhidos
    for (i = 0; i < d.c; i++)
        if (sol[i] == 1)
            count++;
    // Se não tiver exatamente m → inválido
    if (count != d.m) {
        *valid = 0;
        return 0.0;
    }
    // Distância média (soma das distâncias entre pares escolhidos)
    for (i = 0; i < d.c; i++) {
        if (sol[i] == 1) {
            for (j = i + 1; j < d.c; j++) {
                if (sol[j] == 1)
                    soma += dist[i][j];
            }
        }
    }
    *valid = 1;
    return soma / d.m;
}

float eval_individual2(int sol[], struct info d, double dist[][MAX_OBJ], int *valid)
{
    int i, j, count = 0;
    double soma = 0.0;

    // 1. Conta os pontos escolhidos
    for (i = 0; i < d.c; i++)
        if (sol[i] == 1)
            count++;

    // Se é INVÁLIDO: Usamos uma fitness positiva que reflete a proximidade à validade
    if (count != d.m) {
        *valid = 0;

        // Fator de Proximidade: 1.0 / (1.0 + |Count - d.m|)
        // Isto é sempre > 0 e < 1.0.
        // Quanto menor o desvio, maior o fitness (p.e., Desvio=1 -> Fitness=0.5)
        return 1.0 / (1.0 + abs(count - d.m));
    }

    // 2. Distância média (soma das distâncias entre pares escolhidos)
    for (i = 0; i < d.c; i++) {
        if (sol[i] == 1) {
            for (j = i + 1; j < d.c; j++) {
                if (sol[j] == 1)
                    soma += dist[i][j];
            }
        }
    }

    *valid = 1;
    return (float)(soma / d.m);
}

// Reparação simples: garantir exatamente m selecionados
void repara(int sol[], struct info d)
{
    int i, count = 0;

    for (i = 0; i < d.c; i++)
        if (sol[i] == 1) count++;

    // Se tem a mais → remover aleatórios
    while (count > d.m) {
        int pos;
        do pos = random_l_h(0, d.c - 1);
        while (sol[pos] == 0);
        sol[pos] = 0;
        count--;
    }

    // Se tem a menos → adicionar aleatórios
    while (count < d.m) {
        int pos;
        do pos = random_l_h(0, d.c - 1);
        while (sol[pos] == 1);
        sol[pos] = 1;
        count++;
    }
}

// Avalia toda a população pesquisa local
void criaValida(int sol[], struct info d)
{
    for (int i = 0; i < d.c; i++)
        sol[i] = 0;

    int count = 0;
    while (count < d.m) {
        int pos = random_l_h(0, d.c - 1);
        if (sol[pos] == 0) {
            sol[pos] = 1;
            count++;
        }
    }
}

// Avalia toda a população
void evaluate(pchrom pop, struct info d, double dist[][MAX_OBJ])
{
    int i;
    for (i = 0; i < d.popsize; i++) {
        repara(pop[i].p, d);
        //Penalização cega vs não cega
        pop[i].fitness = eval_individual(pop[i].p, d, dist, &pop[i].valido);
        //pop[i].fitness = eval_individual2(pop[i].p, d, dist, &pop[i].valido);
    }
}
