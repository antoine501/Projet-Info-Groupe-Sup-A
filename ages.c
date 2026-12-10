#include <stdio.h>
#include <stdlib.h>
#include "ages.h"
#include "csv.h"

#define LARGEUR_BARRE 16          //la longueur maximale d'une barre de caractères #
#define POURCENT_PAR_DIESE 0.25   //la valeur en pourcentage représentée par un seul caractère #


typedef struct ChainonAge {
    unsigned char age;            // Stocke l'âge (de 0 à 255) associé à ce chaînon
    unsigned int effectifs[3][3]; // Tableau 3x3 des effectifs : ligne = type, colonne = genre
    struct ChainonAge *suivant;   
} ChainonAge; 

typedef struct ChainonAge {
    unsigned char age;            // Stocke l'âge (de 0 à 255) associé à ce chaînon
    unsigned int effectifs[3][3]; // Tableau 3x3 des effectifs : ligne = type, colonne = genre
    struct ChainonAge *suivant;   
} ChainonAge; 

static const char *nom_type_usager(int type){
    if (type == 1) return "Conducteur";
    if (type == 2) return "Passager";
    return "Piéton";
}

static const char *nom_genre(int genre){
    if (genre == 1) return "Homme";
    if (genre == 2) return "Femme";
    return "Non renseigné";
}
static int demander_entier(const char *question, int min, int max){
    char texte[50];
    int valeur;

    while (1) {
        printf("%s", question);
        if (fgets(texte, sizeof(texte), stdin) == NULL) {
            return min;
        }
        if (sscanf(texte, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Saisie invalide : tapez un nombre entre %d et %d.\n", min, max);
    }
}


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



ChainonAge *charger_ages(const char *nom_fichier){ // Lit le CSV et construit la liste chaînée des effectifs par âge

    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCsv ligne;
    ChainonAge *tete = NULL; 
    ChainonAge *chainon; 

    ligne.numero = 0; 
    while (lire_ligne(fichier, &ligne)) { 
        chainon = chercher_age(tete, ligne.age); // Cherche si un chaînon existe déjà pour cet âge
        if (chainon == NULL) { // Si l'âge n'a encore jamais été rencontré
            tete = inserer_age(tete, ligne.age); // Insère un nouveau chaînon trié pour cet âge et met à jour la tête
            chainon = chercher_age(tete, ligne.age); // Récupère le pointeur vers le chaînon nouvellement inséré
        } 
        chainon->effectifs[ligne.type_usager - 1][ligne.genre - 1]++; 
    } 
    fclose(fichier); 
    return tete; 
} 

void liberer_ages(ChainonAge *tete) { 
    ChainonAge *suivant; // Sauvegarde suivant avant de libérer courant

    while (tete != NULL) { 
        suivant = tete->suivant; 
        free(tete); 
        tete = suivant; // Avance sur le chaînon suivant mémorisé
    } 
} 
int compter_categorie(const ChainonAge *chainon, int mode, int categorie, int filtre_type, int filtre_genre){ 
    int somme = 0;
    
    for (int t = 0;t < 3;t++) { // Parcourt les 3 types d'usagers
        for (int g = 0;g < 3;g++) { // Parcourt les 3 genres
            if (filtre_type != 0 && t != filtre_type - 1) continue; //Ignore cette case si un filtre type est actif et ne correspond pas
            if (filtre_genre != 0 && g != filtre_genre - 1) continue; //Ignore cette case si un filtre genre est actif et ne correspond pas
            if ((mode == 1 && t == categorie) || (mode == 2 && g == categorie)) { // Vérifie si la case appartient à la catégorie demandée
                somme += chainon->effectifs[t][g]; 
      } 
      } 
    } 
    return somme; 
} 
void afficher_barre(double pourcentage){ 
    int nb_diese = (pourcentage / POURCENT_PAR_DIESE); //(0,25 % par '#')

    if (nb_diese > LARGEUR_BARRE) { // Plafonne le nombre de '#' à la largeur maximale autorisée
        nb_diese = LARGEUR_BARRE; // Limite la barre à LARGEUR_BARRE caractères
    }
    for (int i = 0; i < LARGEUR_BARRE; i++) { // Affiche exactement LARGEUR_BARRE caractères pour garder l'alignement
        if (i < nb_diese) {
            printf("#");
        } 
       else {
            printf(" ");
        }
        }
    } 
void afficher_pyramide(const ChainonAge *tete, int mode, int filtre_type, int filtre_genre){
    const ChainonAge *chainon;
    int total = 0; // Nombre total de personnes retenues après application des filtres
    int effectif[3];
    int somme_age;
    int c;
    for (chainon = tete; chainon != NULL; chainon = chainon->suivant) { // Premier passage : calcule le total global filtré
        for (c = 0; c < 3; c++) { // Parcourt les 3 catégories affichées en colonnes
            total += compter_categorie(chainon, mode, c, filtre_type, filtre_genre); // Ajoute l'effectif de la catégorie au total général
        } 
    } 
    if (total == 0) {
    printf("Aucune personne ne correspond à ces filtres.\n\n");
    return;
    } 

    printf("\n%d personnes sélectionnées (un # = %f %% de ces personnes)\n", total, POURCENT_PAR_DIESE);
    printf("Age  ");
    for (c = 0; c<3; c++) { // affiche nom des des collone 
        printf("| %-23s", mode == 1 ? nom_type_usager(c+1) : nom_genre(c+1)); // affiche le nom du type (mode 1) ou du genre (mode 2) 
    } 
    printf("\n"); 

    for (chainon = tete; chainon != NULL; chainon = chainon->suivant) { // Second passage : affiche une ligne par âge présent
        somme_age = 0; 
        for (c = 0; c < 3; c++) { // Calcule les effectifs des 3 catégories pour cet âge
            effectif[c] = compter_categorie(chainon, mode, c, filtre_type, filtre_genre);
            somme_age += effectif[c]; 
        } 
        if (somme_age == 0) {
            continue;
        } 
        printf("%3d  ", chainon->age); // Affiche l'âge sur 3 caractères
        for (c = 0; c < 3; c++) { // Affiche le pourcentage et la barre pour chacune des 3 catégories
            double pourcentage = 100.0 * effectif[c] / total; 
            printf("| %5.2f%% ", pourcentage); // Affiche le pourcentage formaté sur 5 caractères avec 2 décimales
            afficher_barre(pourcentage); 
        } 
        printf("\n"); 
    } 
    printf("\n"); 
} 
void lancer_mode_ages(const char *nom_fichier) { 
    ChainonAge *tete = charger_ages(nom_fichier); 
    int mode; 
    int filtre_type; 
    int filtre_genre; 
    
    while (1) { 
        printf("\n1 - Pyramide par type de personne\n"); 
        printf("2 - Pyramide par genre\n"); 
        printf("0 - Quitter\n"); 
        mode = demander_entier("Votre choix : ", 0, 2); 
        if (mode == 0) {
            break; 
        } 
        filtre_type = demander_entier("Filtre type (0 = tous, 1 = conducteur, 2 = passager, 3 = piéton) : ", 0, 3); 
        filtre_genre = demander_entier("Filtre genre (0 = tous, 1 = homme, 2 = femme) : ", 0, 2);
        afficher_pyramide(tete, mode, filtre_type, filtre_genre); 
    } 
    liberer_ages(tete); 
} 
