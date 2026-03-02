#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pesquisaLocal.h"
#include "funcao.h"
#include "utils.h"


//  GERA VIZINHANÇA: troca 1 selecionado por 1 não selecionado
void geraVizinhancaSwap1(int sol[], int viz[], struct info d)
{
    int i, pos1, pos0;


    // copia solução atual
    for (i = 0; i < d.c; i++)
        viz[i] = sol[i];

    // encontra 1 para remover
    do {
        pos1 = random_l_h(0, d.c - 1);
    } while (sol[pos1] != 1);

    // encontra 0 para adicionar
    do {
        pos0 = random_l_h(0, d.c - 1);
    } while (sol[pos0] != 0);

    // swap
    viz[pos1] = 0;
    viz[pos0] = 1;
}

//  GERA VIZINHANÇA: Swap 2x2 (troca 2 selecionados por 2 não selecionados)
void geraVizinhancaSwap2(int sol[], int viz[], struct info d)
{
    int i, pos1A, pos1B, pos0A, pos0B;

    // 1. Copia solução atual
    for (i = 0; i < d.c; i++)
        viz[i] = sol[i];

    // 2. Encontra 2 para remover (pos1A e pos1B)
    do {
        pos1A = random_l_h(0, d.c - 1);
    } while (sol[pos1A] != 1);

    do {
        pos1B = random_l_h(0, d.c - 1);
    } while (sol[pos1B] != 1 || pos1B == pos1A); // Garante que são diferentes

    // 3. Encontra 2 para adicionar (pos0A e pos0B)
    do {
        pos0A = random_l_h(0, d.c - 1);
    } while (sol[pos0A] != 0);

    do {
        pos0B = random_l_h(0, d.c - 1);
    } while (sol[pos0B] != 0 || pos0B == pos0A); // Garante que são diferentes

    // 4. Efetua o Swap 2x2
    viz[pos1A] = 0;
    viz[pos1B] = 0;
    viz[pos0A] = 1;
    viz[pos0B] = 1;
}

//      TREPA-COLINAS — SIMPLES
float trepaColinas(int sol[], struct info d, double dist[][MAX_OBJ])
{
    int i, viz[MAX_OBJ];
    int valido;
    float atual, valorViz;

    atual = eval_individual(sol, d, dist, &valido);

    for (i = 0; i < d.iteracoes; i++)
    {
        geraVizinhancaSwap1(sol, viz, d);
        //geraVizinhancaSwap2(sol, viz, d);
        valorViz = eval_individual(viz, d, dist, &valido);

        // aceita apenas melhora
        if (valorViz > atual) //if (valorViz >= atual) aceita/não aceita iguais
        {
            // copia
            int k;
            for (k = 0; k < d.c; k++)
                sol[k] = viz[k];

            atual = valorViz;
        }
    }

    return atual;
}

//      TREPA-COLINAS com RECRISTALIZAÇÃO (Simulated Annealing)
float trepaColinasSA(int sol[], struct info d, double dist[][MAX_OBJ])
{
    int i, viz[MAX_OBJ], valido;
    float atual, valorViz;

    // parâmetros padrão (podes alterar no d)
    float T    = d.sa_Tmax;
    float Tmin = d.sa_Tmin;
    float alpha = d.sa_alpha;

    atual = eval_individual(sol, d, dist, &valido);

    while (T > Tmin)
    {
        for (i = 0; i < d.sa_L; i++)
        {
            geraVizinhancaSwap1(sol, viz, d);
            //geraVizinhancaSwap2(sol, viz, d);
            valorViz = eval_individual(viz, d, dist, &valido);

            float delta = valorViz - atual;

            // melhor solução
            if (delta > 0) // if (delta >= 0) aceita/não aceita iguais
            {
                int k;
                for (k = 0; k < d.c; k++)
                    sol[k] = viz[k];

                atual = valorViz;
            }
            else
            {
                // aceita pior com probabilidade exp(delta/T)
                float prob = exp(delta / T);
                if (rand_01() < prob)
                {
                    int k;
                    for (k = 0; k < d.c; k++)
                        sol[k] = viz[k];

                    atual = valorViz;
                }
            }
        }

        // Arrefecimento
        T = T * alpha;
    }

    return atual;
}