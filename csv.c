#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
 
// Nombre de lignes ignorées à cause d'une anomalie, et numéro de la première d'entre elles.
//Variables globales de ce fichier : elles servent à prévenir l'utilisateur à la fin de la lecture.
int nb_lignes_ignorees = 0;
int premiere_ligne_ignoree = 0;
 
FILE *ouvrir_csv(const char *nom_fichier){
    
    FILE *fichier = fopen(nom_fichier, "r");
    char entete[200];
 
    if(fichier == NULL){
        fprintf(stderr,"Erreur : impossible d'ouvrir le fichier de données\n");
        exit(1);
    }
    if(fgets(entete, sizeof(entete), fichier) == NULL){                  //verifie que le fichier contient au moin un caractère car si la première ligne est vide on a "/n" 
        fprintf(stderr,"Erreur : le fichier de données est vide\n");     //permet egalement de sauter la première ligne.
        exit(1);
    }
    return fichier;
}
 
    //Vérifie que les valeurs de la ligne sont cohérentes (pour la solidité du code).
   //Complète aussi le genre et l'âge. Renvoie 1 si la ligne est correcte, 0 sinon. 
int ligne_valide(LigneCsv *ligne){
 
    if (ligne->annee < 1 || ligne->annee > 9999) {
        return 0;
    }
    if (ligne->id_accident < 0 || ligne->id_accident > 99999999) {
        return 0;   // la clé de l'AVL suppose un collision_id de 8 chiffres au maximum
    }
    if (ligne->type_usager < 1 || ligne->type_usager > 3) {
        return 0;   // type_usager sert d'indice de tableau
    }
    if (ligne->gravite < 1 || ligne->gravite > 4) {
        return 0;   // gravite sert d'indice de tableau
    }
    if (ligne->trajet < -1 || ligne->trajet > 100) {
        return 0;
    }
 
    //tout genre autre que 1 ou 2 devient 3 = non renseigné 
    if (ligne->genre != 1 && ligne->genre != 2) {
        ligne->genre = 3;
    }
 
    ligne->age = ligne->annee - ligne->annee_naissance;
    if (ligne->age < 0 || ligne->age > 150) {
        return 0;
    }
    return 1;
}
 
int lire_ligne(FILE* fichier, LigneCsv *ligne){
    char texte[200];
    int lus;
 
    while (1) {
        do{
            if (fgets(texte, sizeof(texte), fichier) == NULL){     //verifie si il y'a encore des choses à lire dans le fichier : si fgets renvoie NULL, on est à la fin du fichier
                if (nb_lignes_ignorees > 0) {
                    printf("Attention : %d ligne(s) ignorée(s) car elles contenaient une anomalie (la première : ligne de données n°%d).\n",
                           nb_lignes_ignorees, premiere_ligne_ignoree);
                }
                return 0;
            }
        }while (texte[0] == '\n' || texte[0] == '\r'); //tant que la ligne lu est vide (ne contient que \n pour linux ou \r pou widows) on lit la ligne suivante
 
        ligne->numero++;
 
        lus = sscanf(texte, "%d;%d;%7[^;];%d;%d;%d;%d;%d;%d", //%7[^;] lis 7 caractères et s'arrête à ; ! [^;] signifie "sauf ;", il les ajoutes dans ligne->id-vehicule et ajoute '\0' à la fin, source : chatgpt.
                     &ligne->annee, &ligne->id_accident, ligne->id_vehicule,
                     &ligne->place, &ligne->type_usager, &ligne->gravite,
                     &ligne->genre, &ligne->annee_naissance, &ligne->trajet); //lis dans la variable texte qui contient la ligne qui vient juste d'être lus.
 
        if (lus == 9 && ligne_valide(ligne)) {
            return 1;   // ligne correcte : on la renvoie à l'appelant
        }
 
        // ligne mal formée ou incohérente : on l'ignore et on passe à la suivante
        if (nb_lignes_ignorees == 0) {
            premiere_ligne_ignoree = ligne->numero;
        }
        nb_lignes_ignorees++;
    }
}
