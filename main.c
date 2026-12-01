#include <stdio.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc, char *argv[]) { // argc : nombre d'arguments , argv : tableau contenant ces arguments 
    if (argc != 3) { // Vérification des arguments
        fprintf(stderr, "Usage : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    // Choix du mode
  
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        return run_year_data(argv[2]);
    }
    if (strcmp(argv[1], "AGE_DATA") == 0) { 
        return run_age_data(argv[2]);
    }
    if (strcmp(argv[1], "CRASH_DATA") == 0) {
        return run_crash_data(argv[2]);
    }

    else { // Si l'utilisateur s'est trompé
    fprintf(stderr, "Mode '%s' indisponible.\n", argv[1]);
    fprintf(stderr, "Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA \n");
    return 1;
    }
}
