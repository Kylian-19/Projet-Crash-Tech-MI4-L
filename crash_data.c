
#include <stdio.h>
#include "crash_data.h"

int run_crash_data(const char* nom_fichier) {

    FILE* fichier = fopen(nom_fichier, "r");

    
    if (fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        return 1;
    }

    char ligne[256];
    int nb_lignes = 0;

    
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {
        nb_lignes++;
    }

    
    if (ferror(fichier)) {
        fprintf(stderr, "Erreur lors de la lecture du fichier.\n");
        fclose(fichier);
        return 1;
    }

    fclose(fichier);

    printf("Lecture terminee : %d lignes lues.\n", nb_lignes);

    return 0;
}

