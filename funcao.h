#ifndef FUNCAO_H
#define FUNCAO_H

#include "algoritmo.h"

float eval_individual(int sol[], struct info d, double dist[][MAX_OBJ], int *valid);
float eval_individual2(int sol[], struct info d, double dist[][MAX_OBJ], int *valid);
void repara(int sol[], struct info d);
void criaValida(int sol[], struct info d);
void evaluate(pchrom pop, struct info d, double dist[][MAX_OBJ]);

#endif