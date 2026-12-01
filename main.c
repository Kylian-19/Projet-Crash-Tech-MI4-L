#include <stdio.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc, char *argv[]) { //argc : nombre d'arguments , argv : tableau contenant ces arguments 
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n", argv[0]);
        return 1;
    }

    const char *mode = argv[1];
    const char *filename = argv[2];

  
    if (strcmp(mode, "YEAR_DATA") == 0) { //Mode YEAR_DATA
        return run_year_data(filename);
    }
    if (strcmp(mode, "AGE_DATA") == 0) { //Mode AGE_DATA
        return run_age_data(filename);
    }
    if (strcmp(mode, "CRASH_DATA") == 0) { //Mode CRASH_DATA
        return run_crash_data(filename);
    }

    else if {
    fprintf(stderr, "Erreur : mode '%s' inconnu.\n", mode);
    fprintf(stderr, "Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
    return 1;
    }
}
