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
    if (*current != NULL && (*current)->age == age) { // Si l'âge existe déjà 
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

int split_line(char *line, char *features[], int max) {
    int n = 0;
    char *p = line;
    features[n++] = p; 
    while (*p != '\0' && n < max) {
        if (*p == ';') {
            *p = '\0';           
            features[n++] = p + 1;
        }
        p++;
    }
    return n;
}

int convert(const char *s, long *value) {
    char *end;
    *value = strtol(s, &end, 10);       
    return (end != s && *end == '\0');   
}

int read_age_file(const char *filename, Age **head) {
    FILE *file = fopen(filename, "r"); // ouvre le fichier en mode lecture 
    if (file == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'.\n", filename);
        return 1;
    }
    char line[LINE];
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Erreur : fichier '%s' vide.\n", filename);
        fclose(file);
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0'; 
    }
    fclose(file);
    return 0;
}

