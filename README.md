# Projet-Info-Groupe-Sup-A


Mode	     /            Rôle	                                                          /          Structure utilisée
YEAR_DATA	= nombre d'accidents et de victimes par gravité, pour une année choisie	           / tableau statique de 20 cases
AGE_DATA	= pyramide des âges (en %), par type de personne ou par genre, avec filtres	       /liste chaînée triée (un chaînon = un âge)
CRASH_DATA	= récapitulatif d'un accident recherché par son année et son collision_id	       /AVL → liste de véhicules → liste de victimes
