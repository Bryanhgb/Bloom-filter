#ifndef BLOOM_H
#define BLOOM_H

#include "hash_f.h"
#include "hash.h"

typedef struct bloom_filter {
    int *bits;
    int size;
    hash_func_t *hashfunc;
    int k;
} bloom_filter;

bloom_filter *bloom_init(int size, int k);
void bloom_add(bloom_filter *bf, const char *item);
bool bloom_check(bloom_filter *bf, const char *item);
void bloom_free(bloom_filter *bf);

#endif