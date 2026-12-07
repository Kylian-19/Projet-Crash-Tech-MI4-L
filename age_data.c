#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "age_data.h"

Age *create_node(int age) { // fonction de création d'un nouveau chaînon associé à un âge 
    Age *node = malloc(sizeof(Age));
    if (node == NULL) {
        fprintf(stderr, "Erreur d'allocation aie aie aie.\n");
        exit(1);
    }
    node->age = age;
    node->next = NULL;
    memset(node->count, 0, sizeof(node->count)); // fonction qui remplit le tableau de 0
    return node;
}

Age *insert_age(Age **head, int age) {
    Age **current = head; // double pointeur car on modife l'adresse du chaînon vers lequel il pointe
    while (*current != NULL && (*current)->age < age) {
        current = &(*current)->next;
    }
    if (*current != NULL && (*current)->age == age) { // si l'âge existe déjà 
        return *current;
    } 
    else {
        Age *node = create_node(age);
        node->next = *current; 
        *current = node;       
        return node;
    }
}

void free_list(Age *head) {
    while (head != NULL) {
        Age *next = head->next; //garder le suivant avant de supprimer
        free(head);
        head = next;
    }
}

int split_line(char *line, char *features[]) {
    int f = 0;
    char *p = line; // p pointe sur le 1er caractère de la ligne
    features[f++] = p; 
    while (*p != '\0' && f < FEATURES) {
        if (*p == ';') { // remplace les ";" par '\0' 
            *p = '\0'; // les '\0' permettent de mettre fin à la chaîne de caractères  
            features[f++] = p + 1;
        }
        p++;
    }
    return f; // pour savoir si la ligne est complète 
}

int convert(const char *c, long *val) { // texte à convertir, adresse où sa valeur associée sera rangée
    char *end; 
    *val = strtol(c, &end, 10); // convertit un texte c en nombre en base 10 et end pointe sur le 1er caractère non converti
    return (end != c && *end == '\0'); // return 1 si une chaîne de caractères a bien était convertit en nombre
}

int read_age_file(const char *filename, Age **head) {
    FILE *file = fopen(filename, "r"); // ouvre le fichier en mode lecture 
    if (file == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'.\n", filename);
        return 1;
    }
    char line[LINE]; 
    char *features[FEATURES];
    if (fgets(line, sizeof(line), file) == NULL) { // pour lire une ligne du fichier sur la taille de 'line'
        fprintf(stderr, "Erreur : fichier '%s' vide.\n", filename);
        fclose(file);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0'; // remplace le saut de ligne par le caractère qui termine la chaîne 
        if (split_line(line, features) != FEATURES) {
            continue; // si la condition est vraie, le tour de la boucle est finit
        }
        long year, user_type, gender, birth_year; // déclaration des variables qui prendront les valeurs adéquates
        if (!convert(features[0], &year) || !convert(features[4], &user_type) || !convert(features[7], &birth_year)) {
            continue; // vérification des convertions
        }
        if (!convert(features[6], &gender)) { // si la convertions n'a pas était réussie ...
            gender = 0; // ... certains des "autres" seront des 0
        }
        long age = year - birth_year; // age est bien défini qu'après les !convert
        if (user_type < 1 || user_type > 3 || age < 0 || age > AGE_MAX) {
            continue;
        }
        int gender_index = (gender == 1 || gender == 2) ? (int)gender - 1 : 2; // pour mettre les genres aux bonnes colonnes du tableau
        Age *node = insert_age(head, int age); // pour retourner count
        node->count[user_type - 1][gender_index]++; // les -1 c'est pour indexer vu qu'un tableau commence à 0
        } 
    fclose(file);
    return 0;
}

// Retourne le nombre de personnes d'un chainon (un age) qui respectent les filtres.
// type_filter et gender_filter valent 0 si on ne veut pas filtrer.
unsigned long count_filtered(const Age *node, int type_filter, int gender_filter) {
    unsigned long total = 0;

    for (int i = 0; i < USER_TYPE; i++) {
        // ligne i = type i + 1 : on saute les types qui ne correspondent pas au filtre
        if (type_filter != 0 && type_filter != i + 1) {
            continue;
        }
        for (int j = 0; j < GENDER; j++) {
            // colonne j = genre j + 1 : meme principe
            if (gender_filter != 0 && gender_filter != j + 1) {
                continue;
            }
            total += node->count[i][j];
        }
    }
    return total;
}

// Retourne le nombre total de personnes, tous ages confondus, qui respectent les filtres
unsigned long total_filtered(const Age *head, int type_filter, int gender_filter) {
    unsigned long total = 0;

    for (const Age *cur = head; cur != NULL; cur = cur->next) {
        total += count_filtered(cur, type_filter, gender_filter);
    }
    return total;
}

// Retourne part / total en pourcentage (0 si total vaut 0)
double percentage(unsigned long part, unsigned long total) {
    if (total == 0) {          // evite la division par zero
        return 0.0;
    }
    return 100.0 * part / total;
}


// il reste pas grand chose
