# Projet-Info-Groupe-Sup-A


**Mode:** 	     
YEAR_DATA	= nombre d'accidents et de victimes par gravité, pour une année choisie	           
AGE_DATA	= pyramide des âges (en %), par type de personne ou par genre, avec filtres	       
CRASH_DATA	= récapitulatif d'un accident recherché par son année et son collision_id	       



==**1. Compilation :**==

   make


**2. Exécution :**

./crashTech MODE fichier.csv

avec les 3 modes différents :

- ./crashTech YEAR_DATA fichier.csv
- ./crashTech AGE_DATA fichier.csv
- ./crashTech CRASH_DATA fichier.csv

Les deux arguments sont obligatoires. S'ils sont absents ou incorrects, le programme affiche un message d'erreur explicite et s'arrête.

**3. Utilisation de chaque mode**

Dans tous les menus, on répond en tapant un nombre puis Entrée. Taper 0 permet de quitter. Une saisie invalide est redemandée.

***YEAR_DATA***

Saisir une année entre 2005 et 2024 : le programme affiche le nombre d'accidents de l'année et le nombre de victimes pour chaque gravité (indemnes, tués, blessés graves, blessés légers). On peut consulter autant d'années que l'on veut.


***AGE_DATA***

Choisir la pyramide : 1 par type de personne (conducteur / passager / piéton) ou 2 par genre (homme / femme / non renseigné)
Choisir le filtre de type : 0 tous, 1 conducteur, 2 passager, 3 piéton
Choisir le filtre de genre : 0 tous, 1 homme, 2 femme

Le programme affiche une ligne par âge avec le pourcentage et une barre de # (un # = 0,25 % des personnes sélectionnées, 50 # au maximum). Les pourcentages sont calculés sur l'ensemble des personnes retenues par les filtres.

***CRASH_DATA***

Saisir l'année de l'accident puis son collision_id (les zéros de tête sont facultatifs : 118 ou 00000118). Le programme affiche les véhicules (identifiant et type de trajet) et, pour chacun, la liste de ses victimes (type, genre, âge, gravité). Si aucun accident ne correspond, il l'indique. Année 0 pour quitter.



**4 . Organisation du code**
Fichiers /	Rôle
- main.c        :	     lecture des arguments et choix du mode
- csv.c / csv.h	:ouverture du fichier, lecture et vérification d'une ligne
- annees.c/.h	:mode YEAR_DATA (tableau statique de 20 années)
- ages.c/.h	:mode AGE_DATA (liste chaînée triée, un chaînon par âge)
- avl.c/.h	:AVL des accidents, listes de véhicules et de victimes
- crash.c/.h	:mode CRASH_DATA (chargement, recherche, affichage)
- Makefile	:compilation (make) et nettoyage (make clean)







