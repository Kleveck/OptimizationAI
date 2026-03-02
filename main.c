#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algoritmo.h"
#include "funcao.h"
#include "utils.h"
#include "pesquisaLocal.h"

#define DEFAULT_RUNS 10

int main(int argc, char *argv[])
{
    char filename[100];
    struct info params;

    chrom best_run, best_ever;
    int gen, r, runs, i, num;

    double dist[MAX_OBJ][MAX_OBJ];
    float mbf = 0.0;
    float best_global = -9999999;

    // Ler argumentos
    if (argc >= 2)
        strcpy(filename, argv[1]);
    else {
        printf("Nome do ficheiro: ");
        //scanf("%s", filename);
        scanf("%d",&num);
        if (num == 5)
            strcpy(filename, "tourism_5.txt");
        if (num == 20)
            strcpy(filename, "tourism_20.txt");
        if (num == 50)
            strcpy(filename, "tourism_50.txt");
        if (num == 100)
            strcpy(filename, "tourism_100.txt");
        if (num == 250)
            strcpy(filename, "tourism_250.txt");
        if (num == 500)
            strcpy(filename, "tourism_500.txt");
    }

    runs = (argc == 3 ? atoi(argv[2]) : DEFAULT_RUNS);
    if (runs <= 0) return 0;

    init_rand();
    params = init_data(filename, dist);

    int modo = 4;
    /*
       1 = Pesquisa Local
       2 = Algoritmo Evolutivo
       3 = Híbrido 1
       4 = Híbrido 2
    */


    params.sa_Tmax = 10.0;
    params.sa_Tmin = 0.001;
    params.sa_L    = 20;
    // Escolha qual dos alphas irá testar em cada execução
    //params.sa_alpha = 0.75;
    params.sa_alpha = 0.95;


    // Parâmetros do Algoritmo Evolutivo
    params.popsize = 100;    // Tamanho da População
    params.iteracoes = 500; // Numero de iterações/Gerações
    // Parâmetros a serem variados no estudo

    params.pr = 0.7;         // Probabilidade de Recombinação (Crossover)
    params.pm = 0.1;        // Probabilidade de Mutação

    //params.tsize = 2;        // Tamanho do Torneio (Torneio de 2)

    for (r = 0; r < runs; r++) {

        printf("\nRepeticao: %d", r + 1);

        float best_this_run = 0;

        if (modo == 1)
        {
            int sol[MAX_OBJ];

            // Criar solução inicial válida
            criaValida(sol, params);

            float fitness;

            // -------- TREPA COLINAS SIMPLES ----------
            fitness = trepaColinas(sol, params, dist);
            // -------- TREPA COLINAS SA ----------
            //fitness = trepaColinasSA(sol, params, dist);


            best_this_run = fitness;
            printf("\nBest individual: %4.1f\n", fitness);

        }
        else if (modo == 2) {
            pchrom pop = NULL, parents = NULL, offspring = NULL;
            chrom best_run;

            // Cria população
            pop = init_pop(params);
            parents = malloc(sizeof(chrom) * params.popsize);
            offspring = malloc(sizeof(chrom) * params.popsize);
            if (parents==NULL || offspring==NULL)
            {
                printf("Erro na alocacao de memoria\n");
                exit(1);
            }

            evaluate(pop, params, dist);
            best_run = pop[0];
            gen = 0;

            while (gen < params.iteracoes)
            {
                // Torneio vs rouleta
                tournament(pop, params, parents);
                //rouleta(pop, params, parents);

                genetic_operators(parents, params, offspring);
                evaluate(offspring, params, dist);

                // Substituição Total: a nova geração substitui a antiga
                for (i = 0; i < params.popsize; i++) {
                    pop[i] = offspring[i];
                }

                // Best da geração
                best_run = get_best(pop, params, best_run);
                gen++;
            }
            int inv = 0;
            for (i = 0; i < params.popsize; i++) {
                if (pop[i].valido == 0) {
                    inv++;
                }
            }

            best_this_run = best_run.fitness;
            printf("\nBest individual: %4.1f\n", best_run.fitness);
            printf("Percentagem Invalidos: %.2f%%", 100.0 * inv / params.popsize);

            free(parents);
            free(offspring);
            free(pop);
        }


        // MODO HÍBRIDO (EA + Pesquisa Local)
        else if (modo == 3)
        {
            pchrom pop = NULL, parents = NULL, offspring = NULL;
            chrom best_run;

            // Cria população
            pop = init_pop(params);
            parents = malloc(sizeof(chrom) * params.popsize);
            offspring = malloc(sizeof(chrom) * params.popsize);
            if (parents==NULL || offspring==NULL)
            {
                printf("Erro na alocacao de memoria\n");
                exit(1);
            }

            evaluate(pop, params, dist);
            best_run = pop[0];
            gen = 0;

            while (gen < params.iteracoes)
            {
                tournament(pop, params, parents);
                genetic_operators(parents, params, offspring);
                evaluate(offspring, params, dist);

                // Substituição Total
                for (i = 0; i < params.popsize; i++) {
                    pop[i] = offspring[i];
                }

                best_run = get_best(pop, params, best_run);
                gen++;
            }

            // Aplica trepa-colinas a TODA a população final
            for (i = 0; i < params.popsize; i++) {
                pop[i].fitness = trepaColinasSA(pop[i].p, params, dist);
                pop[i].valido = 1; // Trepa-colinas garante validade
            }

            // Atualiza o melhor após o melhoramento
            best_run = get_best(pop, params, best_run);

            int inv = 0;
            for (i = 0; i < params.popsize; i++) {
                if (pop[i].valido == 0) {
                    inv++;

                }
            }

            best_this_run = best_run.fitness;
            printf("\nBest individual: %4.1f\n", best_run.fitness);
            printf("Percentagem Invalidos: %.2f%%", 100.0 * inv / params.popsize);

            free(parents);
            free(offspring);
            free(pop);
        }
        // MODO HÍBRIDO 2
        else if (modo == 4)
        {
            pchrom pop = NULL, parents = NULL, offspring = NULL;
            chrom best_run, elite;

            // Cria população
            pop = init_pop(params);
            parents = malloc(sizeof(chrom) * params.popsize);
            offspring = malloc(sizeof(chrom) * params.popsize);
            if (parents==NULL || offspring==NULL)
            {
                printf("Erro na alocacao de memoria\n");
                exit(1);
            }

            evaluate(pop, params, dist);

            /*// Aplica trepa-colinas a TODA a população inicial
            for (i = 0; i < params.popsize; i++) {
                pop[i].fitness = trepaColinas(pop[i].p, params, dist);
                pop[i].valido = 1; // Trepa-colinas garante validade
            }*/

            best_run = pop[0];
            gen = 0;

            while (gen < params.iteracoes)
            {
                tournament(pop, params, parents);
                genetic_operators(parents, params, offspring);
                evaluate(offspring, params, dist);

                /*// Aplica trepa-colinas a TODA a população intermedia
                for (i = 0; i < params.popsize; i++) {
                    repara(offspring[i].p, params);
                    pop[i].fitness = trepaColinas(pop[i].p, params, dist);
                    pop[i].valido = 1; // Trepa-colinas garante validade
                }*/


                /*// ELITISMO: Substituir o PIOR offspring pelo elite
                int pior_idx = 0;
                float pior_fitness = offspring[0].fitness;
                for (int j = 1; j < params.popsize; j++) {
                    if (offspring[j].fitness < pior_fitness) {
                        pior_fitness = offspring[j].fitness;
                        pior_idx = j;
                    }
                }

                // Se o elite for melhor que o pior, substitui
                if (elite.fitness > pior_fitness) {
                    offspring[pior_idx] = elite;
                }*/

                // Substituição Total
                for (i = 0; i < params.popsize; i++) {
                    pop[i] = offspring[i];
                }

                best_run = get_best(pop, params, best_run);
                gen++;
            }


            // Aplica trepa-colinas a TODA a população final
            for (i = 0; i < params.popsize; i++) {
                pop[i].fitness = trepaColinas(pop[i].p, params, dist);
                pop[i].valido = 1; // Trepa-colinas garante validade
            }


            // Atualiza o melhor após o melhoramento
            best_run = get_best(pop, params, best_run);

            int inv = 0;
            for (i = 0; i < params.popsize; i++) {
                if (pop[i].valido == 0) {
                    inv++;

                }
            }

            best_this_run = best_run.fitness;
            printf("\nBest individual: %4.1f\n", best_run.fitness);
            printf("Percentagem Invalidos: %.2f%%", 100.0 * inv / params.popsize);

            free(parents);
            free(offspring);
            free(pop);
        }

        mbf += best_this_run;
        if (best_this_run > best_global)
            best_global = best_this_run;
    }


    // RESULTADOS FINAIS

    printf("\n\nRESULTADOS FINAIS\n");
    printf("MBF = %.3f\n", mbf / runs);
    printf("Best = %.3f\n", best_global);

    // --- CÓDIGO PARA GUARDAR RESULTADOS NUM FICHEIRO ---
    FILE *f_csv = fopen("resultados_calibracao.csv", "a"); // Abre o ficheiro em modo 'a' (append)
    if (f_csv != NULL) {
        // Usa fprintf para escrever apenas o Best e MBF no ficheiro
        // Usei %.3f para manter 3 casas decimais e espaço para separar colunas
        fprintf(f_csv, "%.3f;%.3f\n", best_global, mbf / runs);
        fclose(f_csv);
    }

    printf("\nRESULTADOS_CSV:\n"); // Linha para facilitar a identificação do output
    printf("%.3f    %.3f\n", best_global, mbf / runs);

    return 0;
}
