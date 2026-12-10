#include <stdio.h>
#include <stdlib.h>
#include "annees.h"
#include "csv.h"


#define PREMIERE_ANNEE 2005

#define NB_ANNEES 20

typedef struct{
int gravite [4];
int nb_accidents;
int nb_ids;        //nb de id dans le tableau
int *ids;         // id de l'accident 
int capacite;      // taille du tableau alloué
}Annee;

void initialiser_annees(Annee annees[]){
  for (int i = 0; i < NB_ANNEES;i++){
    for(int j= 0; j< 4 ; j++){
    annees[i].gravite[j]=0;
    }
    annees[i].nb_accidents=0;
    annees[i].ids=NULL;
    annees[i].nb_ids=0;
    annees[i].capacite=0;

  }
}

void ajouter_id(Annee *annee,int id){
  if (annee->nb_ids == annee->capacite){
    if (annee->capacite == 0){
    annee->capacite = 100;
  }
    else{
  annee->capacite =annee->capacite *2;

    }
int *tmp = realloc(annee->ids, annee->capacite * sizeof(int));

if (tmp == NULL) {
    fprintf(stderr, "Erreur allocation mémoire\n");
    free(annee->ids);
    exit(1);
}

annee->ids = tmp;

}
annee->ids[annee->nb_ids]= id;    //
annee->nb_ids++;                   //permet de preparer annee->ids = id suivant
}

void tri_rapide(int tableau[],int debut,int fin){
  if (debut>=fin){
  return;
  }
int pivot=tableau[(debut +fin)/2];
int i =debut;
int j =fin ;
int tmp;
while(i<=j){
  while(tableau[i]<pivot){
  i++;
  }
  while(tableau[j]>pivot){
  j--;
  }
  if (i<=j){
  tmp=tableau[i];
  tableau[i]=tableau[j];
tableau[j]= tmp;
  i++;
  j--;
  }
}
tri_rapide(tableau,debut,j); //on fait le tri sur la partie gauche
tri_rapide(tableau,i,fin);    //on fait le tri sur la partie droite
}

void charger_annees(const char *nom_fichier, Annee annees[]) {// Charge les données du CSV dans le tableau des années
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCsv ligne;
    int indice;

    ligne.numero = 0;
    while (lire_ligne(fichier, &ligne)) {
        indice = ligne.annee - PREMIERE_ANNEE;    // Convertit l'année en indice de tableau
        if (indice < 0 || indice >= NB_ANNEES) {
            fprintf(stderr,"une année du fichier n'est pas comprise entre 2005 et 2024");
              fclose(fichier);
            exit(1);
        }
        annees[indice].gravite[ligne.gravite - 1]++;      //ajoute 1 victime pour cette année et avec cette gravité
        ajouter_id(&annees[indice], ligne.id_accident);    // Ajoute l'id d'accident dans le tableau dynamique de l'année
    }
    fclose(fichier);
}


void compter_accidents(Annee *annee){

    if (annee->nb_ids > 0) {                                  //au moins un identifiant pour cette année
        tri_rapide(annee->ids, 0, annee->nb_ids - 1);       // Trie les identifiants par ordre croissant pour regrouper les doublons
        annee->nb_accidents = 1;                            // Initialise à 1 car on sait qu'il y en a deja un 
        for (int i = 1; i < annee->nb_ids; i++) { 
            if (annee->ids[i] != annee->ids[i - 1]) {        // Vérifie si l'id courant est différent du précédent
                annee->nb_accidents++;
            }
        }
    }
    free(annee->ids);   // on n'a plus besoin des identifiants 
    annee->ids = NULL;
  annee->nb_ids = 0;
annee->capacite = 0;
}

static char *nom_gravite(int gravite){
    if (gravite == 1) return "Indemne";
    if (gravite == 2) return "Tué";
    if (gravite == 3) return "Blessé grave";
    return "Blessé léger";
}


void afficher_annee(const Annee *annee, int numero_annee){

    printf("\n===== Année %d =====\n", numero_annee);
    printf("Nombre d'accidents : %d\n", annee->nb_accidents);
    printf("Victimes selon la gravité :\n");
    for (int g = 1; g <= 4; g++) {     // parcourt les 4 niveaux de gravité                               
        printf("  %s : %d\n", nom_gravite(g), annee->gravite[g - 1]);
    }
    printf("\n");
}
static int demander_annee(char *question, int min, int max){
    char texte[50];
    int valeur;

    while (1) {
        printf("%s", question);
         
        if (fgets(texte, sizeof(texte), stdin) == NULL) { //NULL si rien à lire ou s'il y a eu une erreur de lecture
            return min;
        }
        if (sscanf(texte, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Saisie invalide : tapez un nombre entre %d et %d.\n", min, max);
    }
}

void lancer_mode_annees(const char *nom_fichier)
{
    Annee annees[NB_ANNEES];
    int choix;

    initialiser_annees(annees);
    charger_annees(nom_fichier, annees);
    for (int i = 0; i < NB_ANNEES; i++) {
        compter_accidents(&annees[i]);
    }

    printf("Données chargées. Statistiques disponibles de 2005 à 2024.\n");
    while (1) {
        choix = demander_annee("Année à consulter (2005 à 2024, 0 pour quitter) : ", 2005, 2024);
        if (choix == 0) {
            break;
        }
        if (choix < PREMIERE_ANNEE) {
            printf("Il n'y a pas de données avant 2005.\n");
        } else {
            afficher_annee(&annees[choix - PREMIERE_ANNEE], choix);
        }
    }
}









 


