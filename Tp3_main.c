#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#include "hash.h"
#include "hash_f.h"
#include "utils.h"
#include "bloom.h"

#define TAILLE_MAX 256


int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage : %s <fichier1> <fichier2>\n", argv[0]);
        return 1;
    }

    const char *fichier1 = argv[1];
    const char *fichier2 = argv[2];

    /* Taille de la table */
    int nb_lignes = compter_lignes(fichier1);
    int nb_lignes2 = compter_lignes(fichier2);
    int capacite  = nb_lignes + nb_lignes2*5;

    /* Construire la table avec les mots du fichier 1 */
    bloom_filter *bf = bloom_init(capacite, 3);

    /* Remplir le filtre de Bloom */
    int nb_mots = remplir_table_bloom(bf, fichier1);

    /* Afficher les stats du filtre de Bloom */
    afficher_stats_bloom(bf, nb_mots);

    /* Calculer et afficher l'intersection */
    printf("\n=== Mots communs aux deux fichiers ===\n");
    int nb_communs = calculer_intersection_bloom(bf, fichier2);
    printf("\nNombre de mots communs : %d\n", nb_communs);

    bloom_free(bf);
    return 0;
}