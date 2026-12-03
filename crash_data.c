

#include <stdio.h>
#include <string.h>
#include "crash_data.h"


int decouper_ligne(char* ligne, char* champs[]) {

    int i = 0;
    char* element = strtok(ligne, ";\r\n");

    while (element != NULL && i < 9) {
        champs[i] = element;
        i++;

        element = strtok(NULL, ";\r\n");
    }

    
    return i;
}



int run_crash_data(const char* nom_fichier) {

    FILE* fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        return 1;
    }

    char ligne[256];
    char* champs[9];
    int nb_lignes = 0;

    
    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        nb_lignes++;

        int nb_champs = decouper_ligne(ligne, champs);

        if (nb_champs != 9) {
            fprintf(stderr, "Ligne %d invalide : %d champs trouves au lieu de 9.\n",
                    nb_lignes, nb_champs);
            continue;
        }

        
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

