#include <stdio.h>
#include <stdlib.h>
#include "ages.h"
#include "csv.h"




typedef struct ChainonAge {
    unsigned char age;            // Stocke l'âge (de 0 à 255) associé à ce chaînon
    unsigned int effectifs[3][3]; // Tableau 3x3 des effectifs : ligne = type, colonne = genre
    struct ChainonAge *suivant;   
} ChainonAge; 

ChainonAge *chercher_age(ChainonAge *tete, int age){
    ChainonAge *courant = tete; 

    while (courant != NULL && courant->age < age) { // Avance tant qu'on n'est pas à la fin et que l'âge courant est inférieur à "age"
        courant = courant->suivant; 
    } 
    if (courant != NULL && courant->age == age) { // Vérifie si le chaînon trouvé correspond exactement à "age"
        return courant; // Renvoie l'adresse du chaînon trouvé
    } 
    return NULL;
} 

ChainonAge *inserer_age(ChainonAge *tete, int age) {
    ChainonAge *nouveau = malloc(sizeof(ChainonAge)); 
    ChainonAge *courant; 
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : mémoire insuffisante\n");
        exit(1);
    }
  
    nouveau->age = age; 
    for (int t = 0; t < 3; t++) { // Parcourt les 3 lignes (types d'usagers)
        for (int g = 0; g < 3; g++) { // Parcourt les 3 colonnes (genres )
            nouveau->effectifs[t][g] = 0; // Initialise chaque compteur d'effectif à 0
        } 
    } 

    if (tete == NULL || age < tete->age) { // Cas où la liste est vide ou où 'age' doit être placé en tête
        nouveau->suivant = tete;
        return nouveau; 
    } 
  
    courant = tete;
    while (courant->suivant != NULL && courant->suivant->age < age) { // Avance tant que le chaînon suivant a un âge plus petit
        courant = courant->suivant; 
    } 
    nouveau->suivant = courant->suivant; 
    courant->suivant = nouveau;
    return tete; 
}
