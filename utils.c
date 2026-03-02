#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"

// Inicializador do gerador de aleatórios
void init_rand()
{
    srand((unsigned) time(NULL));
}

// Leitura do ficheiro de entrada (formato do TP2)
struct info init_data(char *filename, double dist[][MAX_OBJ])
{
    struct info d;
    FILE *f;
    int i, j, a, b;
    double value;
    char s1[10], s2[10];
    d.max_dist = 0.0;

    //f = fopen("tourism_500.txt", "rt");
    f = fopen(filename, "rt");

    if (!f) {
        printf("Erro: ficheiro não encontrado.\n");
        exit(1);
    }

    // Primeira linha: C e m
    fscanf(f, "%d %d", &d.c, &d.m);

    // Inicializar matriz com zeros
    for (i = 0; i < d.c; i++)
        for (j = 0; j < d.c; j++)
            dist[i][j] = 0.0;

    // Ler pares e preencher matriz simétrica
    while (fscanf(f, "%s %s %lf", s1, s2, &value) == 3) {

        // extrair índices numéricos (e1 → 1, e23 → 23)
        a = atoi(s1 + 1) - 1;
        b = atoi(s2 + 1) - 1;

        dist[a][b] = value;
        dist[b][a] = value;

        // Calcula max_dist enquanto lemos
        if (value > d.max_dist) {
            d.max_dist = value;
        }
    }

    fclose(f);
    return d;
}

// Moeda
int flip()
{
    if ((((float)rand()) / RAND_MAX) < 0.5)
        return 0;
    else
        return 1;
}

// Criação da população inicial
pchrom init_pop(struct info d)
{
    int i, j;
    pchrom indiv;

    indiv = malloc(sizeof(chrom) * d.popsize);
    if (indiv==NULL)
    {
        printf("Erro na alocacao de memoria\n");
        exit(1);
    }

    for (i = 0; i < d.popsize; i++)
        for (j = 0; j < d.c; j++)
            indiv[i].p[j] = flip();

    return indiv;
}

// Melhor indivíduo
chrom get_best(pchrom pop, struct info d, chrom best)
{
    int i;

    for (i=0; i<d.popsize; i++)
    {
        if (best.fitness < pop[i].fitness)
            best=pop[i];
    }
    return best;
}

int random_l_h(int min, int max)
{
    return min + rand() % (max - min + 1);
}

float rand_01()
{
    return ((float) rand()) / RAND_MAX;
}

// Mostrar solução
void write_best(chrom x, struct info d)
{
    int i;
    printf("\nBest individual: %4.1f\n", x.fitness);
    for (i = 0; i < d.c; i++)
        printf("%d", x.p[i]);
    printf("\n");
}