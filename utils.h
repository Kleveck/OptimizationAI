#ifndef UTILS_H
#define UTILS_H

#include "algoritmo.h"

void init_rand();
struct info init_data(char *filename, double dist[][MAX_OBJ]);
int flip();
pchrom init_pop(struct info d);
chrom get_best(pchrom pop, struct info d, chrom best);
int random_l_h(int min, int max);
float rand_01();
void write_best(chrom x, struct info d);

#endif