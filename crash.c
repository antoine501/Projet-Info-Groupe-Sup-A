#include <stdio.h>
#include "crash.h"
#include "avl.h"
#include "csv.h"
 
//OUTILS ========================================================================

static int demander_entier(const char *question, int min, int max){
    char texte[50];
    int valeur;

    while (1) {
        printf("%s", question);
        // Si l'entrée est fermée, on renvoie min (= "quitter" dans nos menus) 
        if (fgets(texte, sizeof(texte), stdin) == NULL) {
            return min;
        }
        if (sscanf(texte, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Saisie invalide : tapez un nombre entre %d et %d.\n", min, max);
    }
}

static const char *nom_type_usager(int type){
    if (type == 1){
        return "Conducteur";
    }
    if (type == 2){
        return "Passager";
    }
    else {
        return "Piéton";
    }
}

static const char *nom_genre(int genre){
    if (genre == 1){
        return "Homme";
    }
    if (genre == 2){
        return "Femme";
    }
    else {
        return "Non renseigné";
    }
}

static const char *nom_gravite(int gravite){
    if (gravite == 1){
        return "Indemne";
    }
    if (gravite == 2){
        return "Tué";
    }
    if (gravite == 3){
        return "Blessé grave";
    }
    else {
        return "Blessé léger";
    }
}

static const char *nom_trajet(int trajet)
{
    if (trajet <= 0) return "Non renseigné";
    switch (trajet) {
        case 1: return "Domicile - travail";
        case 2: return "Domicile - école";
        case 3: return "Courses";
        case 4: return "Déplacement professionnel";
        case 5: return "Loisirs";
        default: return "Autre";
    }
}
//OUTILS ==========================================================================


// Lit tout le fichier et construit l'AVL des accidents. 
Accident *charger_accidents(const char *nom_fichier)
{
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCsv ligne;
    Accident *racine = NULL;
    Accident *accident;
    long long cle;
    int h;   // indique à l'insertion AVL si l'arbre a grandi 
 
    ligne.numero = 0;
    while (lire_ligne(fichier, &ligne)) {
        cle = calculer_cle(ligne.annee, ligne.id_accident);
        accident = rechercher_accident(racine, cle);
        if (accident == NULL) {
            racine = inserer_accident(racine, cle, &h);
            accident = rechercher_accident(racine, cle);
        }
        ajouter_victime(accident, &ligne);
    }
    fclose(fichier);
    return racine;
}
 
void afficher_accident(const Accident *accident)          //parcours les 2 piles de tout le noeuds pour les afficher
{
    const Vehicule *vehicule;
    const Victime *victime;
 
    printf("\n===== Accident %lld (année %lld, numéro %08lld) =====\n",
           accident->cle, accident->cle / 100000000, accident->cle % 100000000);
 
    for (vehicule = accident->vehicules; vehicule != NULL; vehicule = vehicule->suivant) {
        printf("\nVéhicule %s - trajet : %s\n", vehicule->id, nom_trajet(vehicule->trajet));
        for (victime = vehicule->victimes; victime != NULL; victime = victime->suivant) {
            printf("   - %s, %s, %d ans, %s\n", nom_type_usager(victime->type),
                   nom_genre(victime->genre), victime->age, nom_gravite(victime->gravite));
        }
    }
    printf("\n");
}
 
void lancer_mode_accidents(const char *nom_fichier)
{
    Accident *racine = charger_accidents(nom_fichier);
    Accident *accident;
    int annee, id_accident;
 
    printf("Données chargées.\n");
    while (1) {
        annee = demander_entier("\nAnnée de l'accident (0 pour quitter) : ", 0, 9999);
        if (annee == 0) {
            break;
        }
        id_accident = demander_entier("Numéro de l'accident (collision_id) : ", 0, 99999999);
 
        accident = rechercher_accident(racine, calculer_cle(annee, id_accident));
        if (accident == NULL) {
            printf("Aucun accident ne correspond à cette recherche.\n");
        } else {
            afficher_accident(accident);
        }
    }
    liberer_arbre(racine);
}
