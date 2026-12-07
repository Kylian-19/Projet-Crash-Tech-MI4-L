#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "age_data.h"

// FONCTION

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

// FONCTION 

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

// FONCTION 

void free_list(Age *head) {
    while (head != NULL) {
        Age *next = head->next; //garder le suivant avant de supprimer
        free(head);
        head = next;
    }
}

// FONCTION 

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

// FONCTION 

int convert(const char *c, long *val) { // texte à convertir, adresse où sa valeur associée sera rangée
    char *end; 
    *val = strtol(c, &end, 10); // convertit un texte c en nombre en base 10 et end pointe sur le 1er caractère non converti
    return (end != c && *end == '\0'); // return 1 si une chaîne de caractères a bien été converti en nombre
}

// FONCTION 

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
            continue; // si la condition est vraie, le tour de la boucle est fini
        }
        long year, user_type, gender, birth_year; // déclaration des variables qui prendront les valeurs adéquates
        if (!convert(features[0], &year) || !convert(features[4], &user_type) || !convert(features[7], &birth_year)) {
            continue; // vérification des convertions
        }
        if (!convert(features[6], &gender)) { // si la conversions n'a pas était réussie ...
            gender = 0; // ... certains des "autres" seront des 0
        }
        long age = year - birth_year; // age est bien défini qu'après les !convert
        if (user_type < 1 || user_type > 3 || age < 0 || age > AGE_MAX) {
            continue;
        }
        int gender_index = (gender == 1 || gender == 2) ? gender - 1 : 2; // pour mettre les genres aux bonnes colonnes du tableau
        Age *node = insert_age(head, age); // pour retourner le nœud qui comptera le nombre de personne de cet âge 
        node->count[user_type - 1][gender_index]++; // les -1 c'est pour indexer vu qu'un tableau commence à 0
    }                                        // ++ : compte une personne de +
    fclose(file);
    return 0;
}

// FONCTION 

unsigned long count_filter(const Age *node, int type_filter, int gender_filter) { // unsigned : valeurs positives ou nulles
    unsigned long total = 0; // const : la fonction NE MODIFIE PAS ce qu'elle reçoit 
    for (int i = 0; i < USER_TYPE; i++) { // lignes du tableau 
        if (type_filter != 0 && type_filter != i + 1) {
            continue;
        }
        for (int j = 0; j < GENDER; j++) { // colonnes du tableau 
            if (gender_filter != 0 && gender_filter != j + 1) {
                continue;
            }
            total += node->count[i][j]; // nombre de personnes d'un âge donné correspondant au filtre choisi 
        }
    }
    return total;
}

// FONCTION 

unsigned long total_filter(const Age *head, int type_filter, int gender_filter) {
    unsigned long total = 0;
    for (const Age *current = head; current != NULL; current = current->next) {
        total += count_filter(current, type_filter, gender_filter);
    }
    return total; // nombre de personnes correspondants aux filtres
}

// FONCTION 

double percentage(unsigned long c, unsigned long t) { // calcul c pourcent de t
    if (t == 0) { // pour éviter la division par 0
        return 0.0;
    }
    return 100.00 * c / t; // calcul compliqué
}




#define BAR_WIDTH 50 // longueur maximale d'une barre (en caracteres)

// L'indice correspond a la valeur du filtre (0 = pas de filtre)
static const char *TYPE_NAMES[] = {"tous", "conducteurs", "passagers", "pietons"};
static const char *GENDER_NAMES[] = {"tous", "hommes", "femmes", "autres"};

// Demande un nombre entre min et max, et recommence tant que la saisie est invalide.
// Retourne 0 si l'entree est fermee (fin de fichier), ce qui equivaut a "Quitter".
static int ask_choice(const char *message, int min, int max) {
    char buffer[16];
    long value;

    while (1) {
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0; // plus rien a lire : on quitte
        }
        buffer[strcspn(buffer, "\r\n")] = '\0'; // enleve le retour a la ligne

        if (convert(buffer, &value) && value >= min && value <= max) {
            return (int)value;
        }
        printf("Choix invalide : entrez un nombre entre %d et %d.\n", min, max);
    }
}

// Affiche une barre horizontale par age, proportionnelle a la part de cet age
// dans la population qui respecte les filtres.
static void print_pyramid(const Age *head, int type_filter, int gender_filter) {
    unsigned long total = total_filter(head, type_filter, gender_filter);

    if (total == 0) { // evite aussi la division par zero plus bas
        printf("\nAucune personne ne correspond a ces filtres.\n");
        return;
    }

    // Age le plus represente : sert d'echelle (sa barre fera BAR_WIDTH caracteres)
    unsigned long max = 0;
    for (const Age *cur = head; cur != NULL; cur = cur->next) {
        unsigned long c = count_filter(cur, type_filter, gender_filter);
        if (c > max) {
            max = c;
        }
    }

    printf("\nRepartition par age (%s, %s) : %lu personnes\n",
           TYPE_NAMES[type_filter], GENDER_NAMES[gender_filter], total);
    printf("(la barre la plus longue correspond a l'age le plus represente)\n\n");

    for (const Age *cur = head; cur != NULL; cur = cur->next) {
        unsigned long c = count_filter(cur, type_filter, gender_filter);
        int length = (int)(c * BAR_WIDTH / max); // longueur de la barre

        printf("%3d ans | %5.2f %% | ", cur->age, percentage(c, total));
        for (int i = 0; i < length; i++) {
            putchar('#');
        }
        putchar('\n');
    }
}

// Point d'entree du mode AGE_DATA
int run_age_data(const char *filename) {
    Age *head = NULL;

    if (read_age_file(filename, &head) != 0) {
        return 1; // erreur deja affichee par read_age_file
    }

    int type_filter = 0;   // 0 = tous les types
    int gender_filter = 0; // 0 = tous les genres
    int choice;

    do {
        printf("\n=== AGE_DATA ===\n");
        printf("Filtres actuels : type = %s, genre = %s\n",
               TYPE_NAMES[type_filter], GENDER_NAMES[gender_filter]);
        printf("1. Choisir le type d'usager\n");
        printf("2. Choisir le genre\n");
        printf("3. Afficher la pyramide des ages\n");
        printf("0. Quitter\n");

        choice = ask_choice("Votre choix : ", 0, 3);

        if (choice == 1) {
            type_filter = ask_choice("Type (0=tous, 1=conducteurs, 2=passagers, 3=pietons) : ", 0, 3);
        } else if (choice == 2) {
            gender_filter = ask_choice("Genre (0=tous, 1=hommes, 2=femmes, 3=autres) : ", 0, 3);
        } else if (choice == 3) {
            print_pyramid(head, type_filter, gender_filter);
        }
    } while (choice != 0);

    free_list(head); // on libere toute la liste avant de terminer
    return 0;
}

