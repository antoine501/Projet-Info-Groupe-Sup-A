# Projet-Info-Groupe-Sup-A


**Mode:** 	     
YEAR_DATA	= nombre d'accidents et de victimes par gravité, pour une année choisie	           
AGE_DATA	= pyramide des âges (en %), par type de personne ou par genre, avec filtres	       
CRASH_DATA	= récapitulatif d'un accident recherché par son année et son collision_id	       



**1. Compilation :**

   make


**2. Exécution :**

./crashTech MODE fichier.csv

avec les 3 modes différents :

- ./crashTech YEAR_DATA fichier.csv
- ./crashTech AGE_DATA fichier.csv
- ./crashTech CRASH_DATA fichier.csv

Les deux arguments sont obligatoires. S'ils sont absents ou incorrects, le programme affiche un message d'erreur explicite et s'arrête.
