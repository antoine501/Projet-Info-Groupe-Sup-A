#include <stdio.h>
#include <stdlib.h>

//rappel !! une ligne = une victime.
typedef struct {
    int numero;
    int annee;
    int id_accident;
    int place;
    int type_usager;
    int gravite;
    int genre;
    int anne_naissance;
    int trajet;
    int age;
} LigneCsv;

//
FILE *ouvrir_csv(const char *nom_fichier){
    
    FILE *fichier = fopen(nomfichier, "r");
    char entete[200];

    if(fichier == NULL){
        fprintf(stderr,"Erreur : impossible d'ouvrir le fichier de données");
        exit(1);
    }
    if(fgets(entete, sizeof(entete), fichier) == NULL){                  //verifie que le fichier contient au moin un caractère car si la première ligne est vide on a "/n" 
        fprintf(stderr,"Erreur : le fichier de données est vide");       //permet egalement de sauter la première ligne.
        exit(1);
    }
    return fichier;
}

//fonction qui va afficher erreur avec le numéro de la ligne responsable (dans le tableau) de l'erreur.

void erreur_ligne (int numero, const char *message){
        fprintf(stderr, "Erreur : ligne de données num° %d : %s\n" numero, message);
        exit(1);
}

int lire_ligne(FILE* fichier, LigneCsv *ligne){
    char texte[200];
    int lus;

    do{
        if (fgets(texte, sizeof(texte), fichier) == NULL){     //verifie si il y'a encore des choses à lire dans le fichier, si la ligne est complètement vide fget(...) == NULL (ie) le reste du fichier est vide 
            return 0;  
        }
    }while (texte[0] == '/n' || texte[0] == '\r'); //tant que la ligne lu est vide (ne contient que \n pour linux ou \r pou widows) on lit la ligne suivante et on verfie que le reste du fichier n'est pas vide 

    ligne->numero++;
    
    lus = sscanf(texte, "%d;%d;%7[^;];%d;%d;%d;%d;%d;%d",
                 &ligne->annee, &ligne->id_accident, ligne->id_vehicule,
                 &ligne->place, &ligne->type_usager, &ligne->gravite,
                 &ligne->genre, &ligne->annee_naissance, &ligne->trajet); //lis dans la variable texte qui contient la ligne qui vient juste d'être lus.
    if(lus != 9){
        erreur_ligne(ligne->numero, "ligne mal formée (9 champs séparés par des ';' attendus");
    }
    // on vérifie que les valeurs sont cohérente pour la solidité du code. 
    if (ligne->annee < 1 || ligne->annee > 9999) {
        erreur_ligne(ligne->numero, "année invalide");
    }
    if (ligne->id_accident < 0 || ligne->id_accident > 99999999) {
        erreur_ligne(ligne->numero, "collision_id invalide (8 chiffres au maximum)");
    }
    if (ligne->type_usager < 1 || ligne->type_usager > 3) {
        erreur_ligne(ligne->numero, "user_type invalide (1, 2 ou 3 attendu)");
    }
    if (ligne->gravite < 1 || ligne->gravite > 4) {
        erreur_ligne(ligne->numero, "severity invalide (1 à 4 attendu)");
    }
    if (ligne->trajet < -1 || ligne->trajet > 100) {
        erreur_ligne(ligne->numero, "purpose invalide");
    }

    //tout genre autre que 1 ou 2 devient 3 = non renseigné 
    if (ligne->genre != 1 && ligne->genre != 2) {
        ligne->genre = 3;
    }

    ligne->age = ligne->annee - ligne->annee_naissance;
    if (ligne->age < 0 || ligne->age > 150) {
        erreur_ligne(ligne->numero, "âge incohérent (année de naissance invalide)");
    }
    return 1;
}















