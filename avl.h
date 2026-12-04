#ifndef AVL_H
#define AVL_H

#include "csv.h"

// Maillon de la liste des victimes d'un véhicule 
typedef struct Victime {
    unsigned char age;
    unsigned char type;      // 1 conducteur, 2 passager, 3 piéton 
    unsigned char genre;     // 1 homme, 2 femme, 3 non renseigné 
    unsigned char gravite;   // 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger 
    struct Victime *suivant;
} Victime;

// Maillon de la liste des véhicules d'un accident 
typedef struct Vehicule {
    char id[8];
    signed char trajet;
    Victime *victimes;       // liste chaînée des victimes de ce véhicule 
    struct Vehicule *suivant;
} Vehicule;

//Noeud de l'AVL = un accident 
typedef struct Accident {
    long long cle;           // année * 100000000 + collision_id, par exemple 200500000001 
    int equilibre;           // hauteur du sous-arbre droit - hauteur du sous-arbre gauche 
    struct Accident *gauche;
    struct Accident *droite;
    Vehicule *vehicules;     // liste chaînée des véhicules de l'accident 
} Accident;

// Construit la clé d'un accident à partir de son année et de son collision_id.
long long calculer_cle(int annee, int id_accident);

// Renvoie le noeud de la clé, ou NULL s'il n'existe pas. 
Accident *rechercher_accident(Accident *racine, long long cle);

//Insère un nouvel accident (sans véhicule) et rééquilibre. Renvoie la nouvelle racine.
//h vaut 1 au retour si l'arbre a grandi en hauteur, 0 sinon (utilisé pendant l'insertion). 
Accident *inserer_accident(Accident *racine, long long cle, int *h);

//Ajoute la victime décrite par la ligne dans le bon véhicule de l'accident. 
void ajouter_victime(Accident *accident, const LigneCsv *ligne);

//Libère l'arbre, ses véhicules et ses victimes. 
void liberer_arbre(Accident *racine);

#endif
