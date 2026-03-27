# include <math.h>
#include <stdio.h>
#include "hash.h"

int hash_1(const char *mot, int n)
{
    int j = 0, x = 0;
    for (j = 0; mot[j] != '\0'; j++)
    {
        x += mot[j] % n; // somme des indices ASCII
    }
    return (x % n);
}

int hash_2(const char *mot, int n)
{
    int i = 0, f = 0, g = 0, h = 0, res=0;
	for (i = 0; mot[i] != '\0'; i++)
    {
        f += mot[i]^i;
        g += mot[i];
        h += (17*f + 11*g) % n;
    }
    res = (h % n);

	return res;
}

int hash_3(const char *mot, int n)
{
    int premiers[26]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101};
    int i = 0, f = 0, res=0;
	for (i = 0; mot[i] != '\0'; i++)
    {
        f = premiers[mot[i]-'a']^(mot[i]-'a');
        f %= n;
    }
    res = f;
	return res;
}

// fréquence des caractères dans la littérature anglaise
double importance_char(char c){
    switch (c){
    case 'a' : return 8.08; break;
    case 'b' : return 1.67; break;
    case 'c' : return 3.18; break;
    case 'd' : return 3.99; break;
    case 'e' : return 12.56; break;
    case 'f' : return 2.17; break;
    case 'g' : return 1.8; break;
    case 'h' : return 5.27; break;
    case 'i' : return 7.24; break;
    case 'j' : return 0.14; break;
    case 'k' : return 0.63; break;
    case 'l' : return 4.04; break;
    case 'm' : return 2.60; break;
    case 'n' : return 7.38; break;
    case 'o' : return 7.47; break;
    case 'p' : return 1.91; break;
    case 'q' : return 0.09; break;
    case 'r' : return 6.42; break;
    case 's' : return 6.59; break;
    case 't' : return 9.15; break;
    case 'u' : return 2.79; break;
    case 'v' : return 1; break;
    case 'w' : return 1.89; break;
    case 'x' : return 0.21; break;
    case 'y' : return 1.65; break;
    case 'z' : return 0.07; break;
    return 0;
    }
    return 0;
}

double seuil_char(char c){
    int i;
    double seuil=0;
    for (i=97;i<c;i++){
        seuil+=importance_char(i);
    }
    return seuil;
}

int hash_4(const char *mot, int M)
{
    // 18578/25000
    //moy = 3.57
     int hash = 0;
     int i=0;
     double intervalle=M;
     while (mot[i]!='\0'){
        hash+=seuil_char(mot[i])/100*intervalle;
        intervalle*=importance_char(mot[i])/100;
        i++;
    }
    hash+=i-1;
    hash%=M;
    return hash;
}

int hash_5(const char *mot, int M)
{
    //21845/25000
    //7.26
     int somme = 0;
    int i=0;
    while (mot[i]!='\0'){
        somme+=mot[i]-96;
        i++;
    }

    somme*=somme;
    somme+=mot[0];
    somme = somme % M;

    return somme;
}

int hash_6(const char *mot, int M)
{
    //20891/25000 non utilisées
    //moy = 5.57
     int hash = 0;
     int i=0;
     double intervalle=M;
     while (mot[i]!='\0'){
        hash+=seuil_char(mot[i])/100*intervalle;
        intervalle*=importance_char(mot[i])/100;
        i++;
    }
    hash%=M;

    return hash; 
}

int hash_7(const char *mot, int M)
{
    //10205/25000
    //moy 1.55
    int hash = hash_1(mot,M)+hash_2(mot,M)+hash_3(mot,M)+hash_4(mot,M)+hash_5(mot,M)+hash_6(mot,M);
    hash %= M;
    return hash;
}

int a1_hash_function(const char *word, int table_size) {
    unsigned hash = 101; 
    int c;
    while ((c = *word++)) {
        hash = ((hash << 4) | (hash >> 28)) ^ (c * 37);  
        hash = hash * 3 + (c % 17);  
    }
    return hash % table_size;
}

int a2_hash_function(const char *word, int table_size) {
    unsigned hash = 101;  
    int c;
    while ((c = *word++)) {
        hash = (hash ^ (c * 31)) + ((hash & 0xF) * 7);  
        hash = (hash << 3) ^ (hash >> 5);
    }
    return hash % table_size;  
}


int Bernstein_hachage(const char *cadena, int taille_table_hachage) {

    // Tomando como base la funcion de hash de Dan Bernstein (djb2) 
    // url: http://www.cse.yorku.ca/~oz/hash.html

    unsigned long hash = 5381;
    int c;

    while ((c = *cadena++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    int hash_final2 = (int)(hash % taille_table_hachage);

    return hash_final2 ;
}

int L_hachage_original(const char *mot, int taillemax) {
    unsigned long long final = 1;
	int mot_boucle = 0;
	int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233, 239};
    for (int i = 0; mot[i] != '\0'; i++) {
        mot_boucle = mot[i] - 97;
		for (int j = 0; j <= i; j++){final *= primes[mot_boucle] * (j+1);}
		final = final % 179579000715630601;
		//if (final < 0) {final += 179579000715630601;}
    }

	int result = final % taillemax;
	if (result < 0) {result += taillemax;}
	
    return result;
}

int s_bon_hachage(const char *chaine, int taille_table_hachage){
    unsigned int hash = 0;

    while(*chaine){
        // Je multiplie la valeur du hachage selon la position du caractère par un nombre premier (ici 31)
        hash *= hash*31;
        //J'effectue un décalage de 3 bits
        hash += *chaine << 3;
        // Enfin j'effectue une rotation de 5 bits pour réduire le nombre de collisions
        hash = (hash << 5) | (hash >> 27);

        chaine++;
    }

    return hash % taille_table_hachage;
}

hash_func_t hashf[12] = {hash_1, hash_2, hash_3, hash_4, hash_5, hash_6, hash_7,a1_hash_function,a2_hash_function,Bernstein_hachage,L_hachage_original,s_bon_hachage};



