#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "annees.h"
#include "ages.h"
#include "crash.h"

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr,"utilisation : ./crashTech MODE fichier.csv (MODE = YEAR_DATA, AGE_DATA ou CRASH_DATA)");
        exit(1);
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        lancer_mode_annees(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        lancer_mode_ages(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        lancer_mode_accidents(argv[2]);
    } else {
        fprintf(stderr,"mode inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA attendu)");
        exit(1);
    }
    return 0;
}
