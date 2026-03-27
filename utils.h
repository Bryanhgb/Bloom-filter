#ifndef UTILS_H
#define UTILS_H
#include "hash.h"
#include "bloom.h"

int compter_lignes(const char *nom_fichier);
void afficher_stats_bloom(const bloom_filter *bf, int nb_mots);
int remplir_table_bloom(bloom_filter *bf, const char *nom_fichier);
int calculer_intersection_bloom(const bloom_filter *bf, const char *nom_fichier2);

#endif
