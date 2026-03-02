#include <stdio.h>
#include <stdlib.h>
#include "algoritmo.h"
#include "utils.h"

// Seleção por torneio
void tournament(pchrom pop, struct info d, pchrom parents)
{
    int i, a, b;

    for (i = 0; i < d.popsize; i++) {
        a = random_l_h(0, d.popsize - 1);
        b = random_l_h(0, d.popsize - 1);

        if (pop[a].fitness > pop[b].fitness)
            parents[i] = pop[a];
        else
            parents[i] = pop[b];
    }
}

//  Seleção por Roleta (Roulette Wheel Selection)
// ===========================================================
void rouleta(pchrom pop, struct info d, pchrom parents)
{
    int i, j;
    float total_fitness = 0.0;
    float *cumulative_fitness;
    float scaled_fitness_min = 0.0;
    float delta = 0.0;

    // 1. FITNESS SCALING (garantir valores não-negativos)
    // Encontra o mínimo fitness na população
    scaled_fitness_min = pop[0].fitness;
    for (i = 1; i < d.popsize; i++) {
        if (pop[i].fitness < scaled_fitness_min) {
            scaled_fitness_min = pop[i].fitness;
        }
    }

    // Se o fitness mais baixo for negativo (ex: com Penalização Não Cega)
    // ajustamos todos os valores adicionando 'delta'
    if (scaled_fitness_min < 0) {
        delta = -scaled_fitness_min;
    }
    // Se o fitness mais baixo for zero (ex: com Penalização Cega), delta é zero.

    // 2. CALCULAR FITNESS TOTAL ESCALADO
    for (i = 0; i < d.popsize; i++) {
        total_fitness += (pop[i].fitness + delta); // Usa o fitness ajustado
    }

    // 3. SELEÇÃO DE PAIS
    if (total_fitness > 0.0) {
        // Aloca espaço para a soma cumulativa (Roleta)
        cumulative_fitness = (float*)malloc(d.popsize * sizeof(float));
        if (cumulative_fitness == NULL) {
            printf("Erro na alocacao de memoria para roleta.\n");
            exit(1);
        }

        // Preencher array cumulativo
        float running_sum = 0.0;
        for (i = 0; i < d.popsize; i++) {
            running_sum += (pop[i].fitness + delta);
            cumulative_fitness[i] = running_sum;
        }

        // Loop de seleção: selecionar popsize pais
        for (i = 0; i < d.popsize; i++) {
            // Gera um número aleatório R no intervalo [0, total_fitness)
            float R = rand_01() * total_fitness;

            // Procura o indivíduo que "apanhou" o número aleatório na roleta
            for (j = 0; j < d.popsize; j++) {
                if (cumulative_fitness[j] >= R) {
                    parents[i] = pop[j];
                    break;
                }
            }
        }
        free(cumulative_fitness);
    } else {
        // Se a população inteira tiver fitness zero (caso extremo), seleciona aleatoriamente.
        printf("Aviso: Total fitness zero. Selecao aleatoria de pais.\n");
        for (i = 0; i < d.popsize; i++) {
            j = random_l_h(0, d.popsize - 1);
            parents[i] = pop[j];
        }
    }
}

// Crossover simples 1 ponto
void crossover(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, point;

    for (i = 0; i < d.popsize; i += 2) {
        // O crossover ocorre com probabilidade d.pr
        if (rand_01() < d.pr) {
            point = random_l_h(0, d.c - 1);
            for (j = 0; j < point; j++) {
                offspring[i].p[j]     = parents[i].p[j];
                offspring[i+1].p[j]   = parents[i+1].p[j];
            }
            for (j = point; j < d.c; j++) {
                offspring[i].p[j]     = parents[i+1].p[j];
                offspring[i+1].p[j]   = parents[i].p[j];
            }
        } else {
            offspring[i]   = parents[i];
            offspring[i+1] = parents[i+1];
        }
    }
}

// Crossover Uniforme (Uniform Crossover)
void crossover_uniforme(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, mask;

    for (i = 0; i < d.popsize; i += 2)
    {
        // O crossover ocorre com probabilidade d.pr
        if (rand_01() < d.pr)
        {
            // Itera sobre todos os genes (d.c)
            for(j = 0; j < d.c; j++)
            {
                mask = flip(); // Gera 0 ou 1 com 50% de probabilidade

                // Se mask é 1, mantemos os genes dos pais na mesma ordem para os filhos
                if(mask == 1)
                {
                    offspring[i].p[j]   = parents[i].p[j];
                    offspring[i+1].p[j] = parents[i+1].p[j];
                }
                // Se mask é 0, trocamos os genes entre os pais para os filhos
                else
                {
                    offspring[i].p[j]   = parents[i+1].p[j];
                    offspring[i+1].p[j] = parents[i].p[j];
                }
            }
        }
        else
        {
            // Se não houver crossover (prob. 1 - d.pr), copiamos os pais para os filhos
            offspring[i]   = parents[i];
            offspring[i+1] = parents[i+1];
        }
    }
}

// Mutação simples (flip bit)
void mutation(pchrom offspring, struct info d)
{
    int i, j;

    for (i = 0; i < d.popsize; i++)
        for (j = 0; j < d.c; j++)
            if (rand_01() < d.pm)
                offspring[i].p[j] = !offspring[i].p[j];
}

//  Mutação por Troca (Swap Mutation) - Garante m constante
void mutation_swap(pchrom offspring, struct info d)
{
    int i, p1, p2;
    int safety = 0;
    const int MAX_TRIES = 1000; // Define o limite máximo de tentativas

    for (i = 0; i < d.popsize; i++)
    {
        // Mutação ocorre com probabilidade d.pm
        if (rand_01() < d.pm)
        {
            // p1: encontra a posição de um gene '0' (um ponto a adicionar)
            safety = 0; // Reinicia contador
            do {
                p1 = random_l_h(0, d.c - 1);
                if (safety++ > MAX_TRIES) goto next_individual; // ESCAPE: se não encontra '0', salta.
            } while (offspring[i].p[p1] != 0 );

            // p2: encontra a posição de um gene '1' (um ponto a remover)
            safety = 0; // Reinicia contador
            do {
                p2 = random_l_h(0, d.c - 1);
                if (safety++ > MAX_TRIES) goto next_individual; // ESCAPE: se não encontra '1', salta.
            } while (offspring[i].p[p2] != 1 );

            // Efetua a troca: (0 -> 1) e (1 -> 0)
            offspring[i].p[p1] = 1;
            offspring[i].p[p2] = 0;
        }
        next_individual:; // Label para o goto
    }
}


// Envolve crossover + mutação
void genetic_operators(pchrom parents, struct info d, pchrom offspring)
{
    // Recombina com um ponto de corte / uniforme
    crossover(parents, d, offspring);
    //crossover_uniforme(parents, d, offspring);

    // Mutação Bit-Flip vs Mutação por Troca - Swap
    //mutation(offspring, d);
    mutation_swap(offspring, d);
}

