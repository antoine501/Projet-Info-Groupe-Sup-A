#include <stdlib.h>
#include <string.h>
#include "avl.h"
#include "outils.h"

long long calculer_cle(int annee, int id_accident)
{
    return (long long)annee * 100000000 + id_accident;
}



int minimum(int x, int y)
{
    return (x < y) ? x : y;
}

int maximum(int x, int y)
{
    return (x > y) ? x : y;
}

int minimum3(int x, int y, int z)
{
    return minimum(minimum(x, y), z);
}

int maximum3(int x, int y, int z)
{
    return maximum(maximum(x, y), z);
}

//Rotation gauche : le fils droit devient la racine du sous-arbre.
//Les formules mettent à jour les équilibres des deux noeuds.
Accident *rotation_gauche(Accident *a)
{
    Accident *pivot = a->droite;
    int eq_a, eq_pivot;

    a->droite = pivot->gauche;
    pivot->gauche = a;

    eq_a = a->equilibre;
    eq_pivot = pivot->equilibre;
    a->equilibre = eq_a - maximum(eq_pivot, 0) - 1;
    pivot->equilibre = minimum3(eq_a - 2, eq_a + eq_pivot - 2, eq_pivot - 1);
    return pivot;
}

//Rotation droite : le fils gauche devient la racine du sous-arbre. 
Accident *rotation_droite(Accident *a)
{
    Accident *pivot = a->gauche;
    int eq_a, eq_pivot;

    a->gauche = pivot->droite;
    pivot->droite = a;

    eq_a = a->equilibre;
    eq_pivot = pivot->equilibre;
    a->equilibre = eq_a - minimum(eq_pivot, 0) + 1;
    pivot->equilibre = maximum3(eq_a + 2, eq_a + eq_pivot + 2, eq_pivot + 1);
    return pivot;
}

// Double rotation gauche : rotation droite du fils droit, puis rotation gauche. 
Accident *double_rotation_gauche(Accident *a)
{
    a->droite = rotation_droite(a->droite);
    return rotation_gauche(a);
}

// Double rotation droite : rotation gauche du fils gauche, puis rotation droite. 
Accident *double_rotation_droite(Accident *a)
{
    a->gauche = rotation_gauche(a->gauche);
    return rotation_droite(a);
}

// Rééquilibre un noeud dont l'équilibre vaut 2 ou -2.
Accident *equilibrer(Accident *a)
{
    if (a->equilibre >= 2) {
        if (a->droite->equilibre >= 0) {
            return rotation_gauche(a);
        }
        return double_rotation_gauche(a);
    }
    if (a->equilibre <= -2) {
        if (a->gauche->equilibre <= 0) {
            return rotation_droite(a);
        }
        return double_rotation_droite(a);
    }
    return a;
}

// Insertion récursive. *h vaut 1 si le sous-arbre a grandi en hauteur, 0 sinon. 
Accident *inserer_accident(Accident *racine, long long cle, int *h)
{
    Accident *nouveau;

    if (racine == NULL) {
        nouveau = malloc(sizeof(Accident));
        if(nouveau == NULL){
            fprintf(stderr,"Erreur allocation : mémoire insuffisante");
            exit(1);
        }
        nouveau->cle = cle;
        nouveau->equilibre = 0;
        nouveau->gauche = NULL;
        nouveau->droite = NULL;
        nouveau->vehicules = NULL;
        *h = 1;
        return nouveau;
    }
    if (cle < racine->cle) {
        racine->gauche = inserer_accident(racine->gauche, cle, h);
        *h = -(*h);   //une croissance à gauche diminue l'équilibre
    } else if (cle > racine->cle) {
        racine->droite = inserer_accident(racine->droite, cle, h);
    } else {
        *h = 0;       // clé déjà présente : rien n'est ajouté 
        return racine;
    }

    if (*h != 0) {
        racine->equilibre = racine->equilibre + *h;
        if (racine->equilibre == 0) {
            *h = 0;   // le sous-arbre le plus bas a rattrapé l'autre 
        } else if (racine->equilibre == 1 || racine->equilibre == -1) {
            *h = 1;   // la hauteur totale a augmenté 
        } else {
            racine = equilibrer(racine);
            *h = 0;   // après rotation, la hauteur est revenue à l'ancienne 
        }
    }
    return racine;
}

Accident *rechercher_accident(Accident *racine, long long cle)
{
    while (racine != NULL && racine->cle != cle) {
        if (cle < racine->cle) {
            racine = racine->gauche;
        } else {
            racine = racine->droite;
        }
    }
    return racine;
}

//Partie listes (véhicules et victimes)

void ajouter_victime(Accident *accident, const LigneCsv *ligne)
{
    Vehicule *vehicule = accident->vehicules;
    Victime *victime;

    // On cherche le véhicule dans la liste de l'accident 
    while (vehicule != NULL && strcmp(vehicule->id, ligne->id_vehicule) != 0) {
        vehicule = vehicule->suivant;
    }

    if (vehicule == NULL) {
        // Nouveau véhicule, ajouté en tête de liste 
        vehicule = malloc(sizeof(Vehicule));
        if(vehicule == NULL){
            fprintf(stderr,"Erreur : mémoire insuffisante");
            exit(1);
        }
        strcpy(vehicule->id, ligne->id_vehicule);
        vehicule->trajet = ligne->trajet;
        vehicule->victimes = NULL;
        vehicule->suivant = accident->vehicules;
        accident->vehicules = vehicule;
    } else if (ligne->type_usager == 1) {
        // Le trajet du véhicule est celui de son conducteur 
        vehicule->trajet = ligne->trajet;
    }

    //Nouvelle victime, ajoutée en tête de la liste du véhicule 
    victime = malloc(sizeof(Victime));
    if(victime == NULL){
        fprintf(stderr,"Erreur : mémoire insuffisante");
        exit(1);
    }
    victime->age = ligne->age;
    victime->type = ligne->type_usager;
    victime->genre = ligne->genre;
    victime->gravite = ligne->gravite;
    victime->suivant = vehicule->victimes;
    vehicule->victimes = victime;
}

// Libération (parcours postfixe)

void liberer_arbre(Accident *racine)
{
    Vehicule *vehicule, *vehicule_suivant;
    Victime *victime, *victime_suivante;

    if (racine == NULL) {
        return;
    }
    liberer_arbre(racine->gauche);
    liberer_arbre(racine->droite);

    vehicule = racine->vehicules;
    while (vehicule != NULL) {
        victime = vehicule->victimes;
        while (victime != NULL) {
            victime_suivante = victime->suivant;
            free(victime);
            victime = victime_suivante;
        }
        vehicule_suivant = vehicule->suivant;
        free(vehicule);
        vehicule = vehicule_suivant;
    }
    free(racine);
}
