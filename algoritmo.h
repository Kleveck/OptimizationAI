#ifndef ALGORITMO_H
#define ALGORITMO_H

#define MAX_OBJ 500

// Estrutura com parâmetros do problema e do EA
struct info {
    int c;               // número total de candidatos (C)
    int m;               // número a selecionar
    int popsize;         // tamanho da população
    float pm;            // probabilidade de mutação
    float pr;            // probabilidade de recombinação
    int tsize;           // tamanho do torneio
    //int numGenerations;  // número de gerações

    int iteracoes;       // número de iterações da pesquisa local

    double max_dist;     // Máxima distância entre dois pontos (para penalização)

    // Para SA
    float sa_Tmax;
    float sa_Tmin;
    float sa_alpha;
    int sa_L;

};

// Estrutura do indivíduo
typedef struct individual chrom, *pchrom;
struct individual {
    int p[MAX_OBJ];     // vetor binário de seleção
    float fitness;      // valor da solução
    int valido;         // 1 = válido (tem exatamente m), 0 = inválido
};

void evaluate(pchrom pop, struct info d, double dist[][MAX_OBJ]);
// Operadores evolutivos
void tournament(pchrom pop, struct info d, pchrom parents);
void rouleta(pchrom pop, struct info d, pchrom parents);
void crossover(pchrom parents, struct info d, pchrom offspring);
void crossover_uniforme(pchrom parents, struct info d, pchrom offspring);
void mutation(pchrom offspring, struct info d);
void mutation_swap(pchrom offspring, struct info d);
void genetic_operators(pchrom parents, struct info d, pchrom offspring);

#endif
