#ifndef PESQUISALOCAL_H
#define PESQUISALOCAL_H

#include "algoritmo.h"

// Tipos de pesquisa local
#define PL_HILL_CLIMBING 1
#define PL_SIMULATED_ANNEALING 2

// Funções principais
float trepaColinas(int sol[], struct info d, double dist[][MAX_OBJ]);
float trepaColinasSA(int sol[], struct info d, double dist[][MAX_OBJ]);

// Gera vizinhaça
void geraVizinhancaSwap1(int sol[], int viz[], struct info d);
void geraVizinhancaSwap2(int sol[], int viz[], struct info d);


#endif //PESQUISALOCAL_H
