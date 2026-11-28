#ifndef CSV_H
#define CSV_H

#include <stdio.h>

// on rappel : Une ligne du fichier CSV = une victime d'un accident.
typedef struct {
    int numero;            // numéro de ligne de données du tableau, pour le message d'erreur!
    int annee;
    int id_accident;       // collision_id (8chiffres MAX!!!!)
    char id_vehicule[8];   // vehicule_id sous forme de texte !!!!
    int place;
    int type_usager;       // 1 conducteur, 2 passager, 3 piéton
    int gravite;           // 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger
    int genre;             // 1 homme, 2 femme, 3 non renseigné (le 3 est donnée par nous)
    int annee_naissance;
    int trajet;
    int age;               // âge lors de l'accident = année - année de naissance, verifier les incohérences
} LigneCsv;

// Ouvre le fichier et saute la ligne d'en-tête. Arrête le programme en cas de problème.
FILE *ouvrir_csv(const char *nom_fichier);

// Lit la ligne suivante. Renvoie 1 si une ligne a été lue, 0 à la fin du fichier. Arrête le programme si la ligne est invalide.
int lire_ligne(FILE *fichier, LigneCsv *ligne);

#endif
