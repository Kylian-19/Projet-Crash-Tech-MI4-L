#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "age_data.h"

// L'indice correspond à la valeur du filtre 
const char *TYPE_NAMES[] = {"tous", "conducteurs", "passagers", "pietons"};
const char *GENDER_NAMES[] = {"tous", "hommes", "femmes", "autres"};

// Créer un nouveau chaînon pour un âge donné 

static Age *create_node(int age) {  
    Age *node = malloc(sizeof(Age));
    if (node == NULL) {
        fprintf(stderr, "\nErreur d'allocation\n");
        exit(1);
    }
    node->age = age;
    node->next = NULL;
    memset(node->count, 0, sizeof(node->count)); // pointe vers le début de la zone mémoire node->count et la remplit de 0 jusqu'à la taille de celle-ci
    return node; 
}

// Crée le chaînon à la bonne place

static Age *insert_age(Age **head, int age) {
    Age **current = head; // double pointeur car on modife l'adresse du chaînon vers lequel il pointe
    while (*current != NULL && (*current)->age < age) { // boucle qui avance jusqu'à la bonne place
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

// Supprime la liste

static void free_list(Age *head) {
    while (head != NULL) {
        Age *next = head->next; //garder le suivant avant de supprimer
        free(head);
        head = next;
    }
}

// Coupe les ";" d'une ligne du CSV

static int split_line(char *line, char *features[]) {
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

// Transforme une chaîne de caractères en nombre

static int convert(const char *c, long *val) { // texte à convertir, adresse où sa valeur associée sera rangée
    char *end; 
    *val = strtol(c, &end, 10); // convertit un texte c en nombre en base 10 et end pointe sur le 1er caractère non converti
    return (end != c && *end == '\0'); // return 1 si une chaîne de caractères a bien été converti en nombre
}

// Lecture du fichier et incrémente le bon compteur dans la liste

static int read_age_file(const char *filename, Age **head) { 
    char line[LINE]; 
    char *features[FEATURES];
    FILE *file = fopen(filename, "r"); // ouvre le fichier en mode lecture 
    if (file == NULL) {
        fprintf(stderr, "\nImpossible d'ouvrir '%s'.\n", filename);
        return 1;
    }
    if (fgets(line, sizeof(line), file) == NULL) { // pour lire une ligne du fichier sur la taille de 'line'
        fprintf(stderr, "\nFichier '%s' vide.\n", filename);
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

// Compte le nombre de personnes d'un âge par rapports aux filtres

static unsigned long count_filter(const Age *node, int type_filter, int gender_filter) { // unsigned : valeurs positives ou nulles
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

// Compte le nombre de personnes de tous âge par rapports aux filtres 

static unsigned long total_filter(const Age *head, int type_filter, int gender_filter) {
    unsigned long total = 0;
    for (const Age *current = head; current != NULL; current = current->next) {
        total += count_filter(current, type_filter, gender_filter);
    }
    return total; // nombre de personnes correspondants aux filtres
}

// Calcul

double percentage(unsigned long c, unsigned long t) { // calcul c pourcent de t
    if (t == 0) { // pour éviter la division par 0
        return 0.0;
    }
    return 100.00 * c / t; // calcul compliqué
}

// Demande un nombre au clavier et redemande tant que la saisie est invalide

static int choice(const char *message) {
    char buffer[16]; 
    long value;
    while (1) { // boucle infinie qui s'arrête à un return.
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) { // stdin : ce qui est tapé au clavier par l'utilisateur 
            return 0; // il n'y a plus rien à lire
        }
        buffer[strcspn(buffer, "\r\n")] = '\0'; // enlève le retour à la ligne
        if (convert(buffer, &value) && value >= MIN && value <= MAX) { 
            return value;
        }
        printf("Choix invalide : entrez un nombre entre %d et %d.\n", MIN, MAX);
    }
}

// Affiche une barre par âge proportionelle à sa part dans la population filtrée 

static void print_pyramid(const Age *head, int type_filter, int gender_filter) {
    unsigned long total = total_filter(head, type_filter, gender_filter);
    if (total == 0) { 
        printf("\nAucune personne ne correspond à ces filtres.\n");
        return; // quitte la fonction 
    }    
    unsigned long max = 0; // l'âge le plus représenté servira d'échelle
    for (const Age *current = head; current != NULL; current = current->next) {
        unsigned long c = count_filter(current, type_filter, gender_filter);
        if (c > max) {
            max = c; // trouve l'âge le plus représenté 
        }
    }
    printf("\nRépartition par âge (%s, %s) : %lu personnes\n", TYPE_NAMES[type_filter], GENDER_NAMES[gender_filter], total);
    printf("\nBarre la plus longue : âge le plus représenté\n"); // à titre informatif
    for (const Age *current = head; current != NULL; current = current->next) {
        unsigned long c = count_filter(current, type_filter, gender_filter);
        int size_bar = c * BAR / max; // longueur de la barre
        printf("%3d ans | %5.2f %% | ", current->age, percentage(c, total)); // %3d : pour aligner l'âge peut importe son nombre de chiffre | %5.2f : 2 décimales et 5 caractères minimum | pour éviter les problèmes "%%" : affiche un unique "%"
        for (int i = 0; i < size_bar; i++) {
            printf("#");
        }
        printf("\n");
    }
}

// MODE AGE_DATA 

int run_age_data(const char *filename) {
    Age *head = NULL;
    if (read_age_file(filename, &head) != 0) {
        return 1; 
    }
    int type_filter = 0;   // 0 = tous les types
    int gender_filter = 0; // 0 = tous les genres
    int option;
    do {
        printf("\nAGE_DATA\n");
        printf("\nFiltres actuels : type = %s, genre = %s\n", TYPE_NAMES[type_filter], GENDER_NAMES[gender_filter]);
        printf("\n1. Choisir le type d'usager\n");
        printf("\n2. Choisir le genre\n");
        printf("\n3. Afficher la pyramide des âges\n");
        printf("\n0. Quitter\n");
        option = choice("\nVotre choix : ");
        if (option == 1) {
            type_filter = choice("Type --- 0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons : \n");
        } else if (option == 2) {
            gender_filter = choice("Genre --- 0 = tous, 1 = hommes, 2 = femmes, 3 = autres : \n");
        } else if (option == 3) {
            print_pyramid(head, type_filter, gender_filter);
        }
    } while (option != 0);
    free_list(head); 
    return 0;
}
