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

int convert(const char *c, long *val) { // texte à convertir, sa valeur associée 
    char *end;
    *val = strtol(c, &end, 10); // convertit un texte s jusqu'à &end en nombre en base 10
    return (end != c && *end == '\0'); 
}

int read_age_file(const char *filename, Age **head) {
    FILE *file = fopen(filename, "r"); // ouvre le fichier en mode lecture 
    if (file == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'.\n", filename);
        return 1;
    }
    char line[LINE]; 
    char *features[FEATURES];
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Erreur : fichier '%s' vide.\n", filename);
        fclose(file);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (split_line(line, features) != FEATURES) {
            continue;
        }
        long year, user_type, gender, birth_year;
        if (!convert(features[0], &year)
            || !convert(features[4], &user_type)
            || !convert(features[7], &birth_year)) {
            continue;
        }
        if (!convert(features[6], &gender)) {
            gender = 0;
        }
        long age = year - birth_year;
        if (user_type < 1 || user_type > 3 || age < 0 || age > 120) {
            continue;
        }
        int gender_idx = (gender == 1 || gender == 2) ? (int)gender - 1 : 2;
        Age *node = insert_age(head, int age);
        node->count[user_type - 1][gender_idx]++;
        }
    fclose(file);
    return 0;
}


