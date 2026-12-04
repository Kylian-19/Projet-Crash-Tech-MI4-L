#include <stdio.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int na, char *a[]) { // na : nombre d'arguments, a[0] : nom du programme, a[1] : mode choisi, a[2] : fichier de données
    if (na != 3) { // S'il y a le bon nombre d'arguments
        fprintf(stderr, "Usage : <%s> <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", a[0]);
        return 1;
    }

    // Choix du mode
  
    if (strcmp(a[1], "YEAR_DATA") == 0) { // strcmp : compare 2 chaînes de caractères 
        return run_year_data(a[2]);
    }
    else if (strcmp(a[1], "AGE_DATA") == 0) { 
        return run_age_data(a[2]);
    }
    else if (strcmp(a[1], "CRASH_DATA") == 0) {
        return run_crash_data(a[2]);
    }

    else { // Si l'utilisateur s'est trompé
        fprintf(stderr, "Mode '%s' indisponible.\n", a[1]);
        fprintf(stderr, "Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA \n");
    return 1;
    }
}
