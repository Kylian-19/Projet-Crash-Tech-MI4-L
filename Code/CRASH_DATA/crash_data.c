/*
 * Mode CRASH_DATA : les accidents sont ranges dans un AVL (cle : annee et
 * collision_id). Chaque accident a une liste chainee de vehicules, et chaque
 * vehicule une liste chainee de victimes.
 * le programme recherche des accidents (annee 0 pour quitter).
 * En cas d'erreur de chargement, run_crash_data retourne 1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "crash_data.h"


/* Une même collision_id peut exister plusieurs années : on combine donc les deux
 * valeurs pour obtenir une clé unique dans l'arbre.
 */
static long make_key(int year, int collision_id){
    return (long)year * KEY_FACTOR + collision_id;
}

/* ===================== AVL ===================== */

static int min(int a, int b){
    if (a < b) {
        return a;
    }
    return b;
}

static int max(int a, int b){
    if (a > b) {
        return a;
    }
    return b;
}


/* Crée un nouveau nœud de l'AVL. Au départ, il n'a ni fils ni véhicule. */
static Accident *create_accident(long key){
    Accident *accident = malloc(sizeof(Accident));

    if (accident != NULL) {
        accident->key = key;
        accident->left = NULL;
        accident->right = NULL;
        accident->vehicles = NULL;
        accident->balance = 0;
    }
    return accident;
}


/* Recherche une clé comme dans un arbre binaire de recherche :
 * à gauche si elle est plus petite, à droite si elle est plus grande.
 */
static Accident *find_accident(Accident *a, long key){
    if (a == NULL) {
        return NULL;
    } else if (a->key == key) {
        return a;
    } else if (key < a->key) {
        return find_accident(a->left, key);
    } else {
        return find_accident(a->right, key);
    }
}


/* Rotation gauche : le fils droit prend la place du nœud déséquilibré.
 * Les calculs à la fin mettent à jour les facteurs d'équilibre des deux nœuds.
 */
static Accident *rotate_left(Accident *a){
    Accident *pivot;
    int balance_a;
    int balance_pivot;

    pivot = a->right;
    a->right = pivot->left;
    pivot->left = a;
    balance_a = a->balance;
    balance_pivot = pivot->balance;
    a->balance = balance_a - max(balance_pivot, 0) - 1;
    pivot->balance = min(min(balance_a - 2, balance_a + balance_pivot - 2), balance_pivot - 1);
    a = pivot;
    return a;
}


/* Même principe que la rotation gauche, mais de l'autre côté. */
static Accident *rotate_right(Accident *a){
    Accident *pivot;
    int balance_a;
    int balance_pivot;

    pivot = a->left;
    a->left = pivot->right;
    pivot->right = a;
    balance_a = a->balance;
    balance_pivot = pivot->balance;
    a->balance = balance_a - min(balance_pivot, 0) + 1;
    pivot->balance = max(max(balance_a + 2, balance_a + balance_pivot + 2), balance_pivot + 1);
    a = pivot;
    return a;
}


/* Cas où le sous-arbre droit penche à gauche : on fait deux rotations. */
static Accident *rotate_double_left(Accident *a){
    a->right = rotate_right(a->right);
    return rotate_left(a);
}


/* Cas symétrique : le sous-arbre gauche penche à droite. */
static Accident *rotate_double_right(Accident *a){
    a->left = rotate_left(a->left);
    return rotate_right(a);
}


/* Un facteur supérieur à 1 indique un arbre trop lourd à droite,
 * inférieur à -1, un arbre trop lourd à gauche. On choisit alors
 * une rotation simple ou double selon l'inclinaison du fils.
 */
static Accident *balance_tree(Accident *a){
    if (a->balance >= 2) {                 
        if (a->right->balance >= 0) {
            return rotate_left(a);
        } else {
            return rotate_double_left(a);
        }
    } else if (a->balance <= -2) {         
        if (a->left->balance <= 0) {
            return rotate_right(a);
        } else {
            return rotate_double_right(a);
        }
    }
    return a;                              
}


/* Insère une clé dans l'AVL. h indique si la hauteur du sous-arbre a changé :
 * cette information permet de mettre à jour les facteurs d'équilibre en remontant.
 */
static Accident *insert_accident(Accident *a, long key, int *h){
    if (a == NULL) {
        a = create_accident(key);
        if (a == NULL) {
            *h = 0;                         
        } else {
            *h = 1;                         
        }
        return a;
    } else if (key < a->key) {
        a->left = insert_accident(a->left, key, h);
        *h = -*h;                           
    } else if (key > a->key) {
        a->right = insert_accident(a->right, key, h);
    } else {
        *h = 0;                             
        return a;
    }
    if (*h != 0) {
        a->balance = a->balance + *h;
        a = balance_tree(a);
        if (a->balance == 0) {
            *h = 0;                         
        } else {
            *h = 1;
        }
    }
    return a;
}

/* ===================== Listes ===================== */


/* On cherche d'abord si ce véhicule est déjà rattaché à l'accident.
 * Sinon, on le crée et on le place en tête de la liste des véhicules.
 */
static Vehicle *find_or_add_vehicle(Accident *accident, const char *id){
    Vehicle *vehicle = accident->vehicles;

    while (vehicle != NULL && strcmp(vehicle->id, id) != 0) {
        vehicle = vehicle->next;
    }
    if (vehicle == NULL) {
        vehicle = malloc(sizeof(Vehicle));
        if (vehicle != NULL) {
            strcpy(vehicle->id, id);        
            vehicle->purpose = NO_DRIVER;   
            vehicle->victims = NULL;
            vehicle->next = accident->vehicles;
            accident->vehicles = vehicle;
        }
    }
    return vehicle;
}

/* ===================== Liberation ===================== */


/* Libère les victimes de chaque véhicule, puis le véhicule lui-même.
 * On garde le pointeur suivant avant free, car le maillon courant disparaît.
 */
static void free_vehicles(Vehicle *vehicle){
    Vehicle *next_vehicle;
    Victim *victim;
    Victim *next_victim;

    while (vehicle != NULL) {
        next_vehicle = vehicle->next;       
        victim = vehicle->victims;
        while (victim != NULL) {
            next_victim = victim->next;
            free(victim);
            victim = next_victim;
        }
        free(vehicle);
        vehicle = next_vehicle;
    }
}


/* Parcours récursif de l'AVL : on libère les deux sous-arbres,
 * puis les listes de véhicules et enfin le nœud accident.
 */
static void free_accidents(Accident *a){
    if (a != NULL) {
        free_accidents(a->left);
        free_accidents(a->right);
        free_vehicles(a->vehicles);
        free(a);
    }
}

/* ===================== Lecture du CSV ===================== */


/* Lit le CSV et construit toute la structure en mémoire.
 * root est un pointeur vers la racine car les insertions AVL peuvent la changer.
 */
static int load_file(const char *file_name, Accident **root){
    const char *header = "year;collision_id;vehicle_id;location;user_type;"
                         "severity;gender;birth_year;purpose";
    char line[128];
    char vehicle_id[7];
    char end;                             
    int field_count;
    int year, collision_id, location, user_type, severity, gender, birth_year, purpose;
    int line_number = 1;                    
    int line_count = 0;
    int accident_count = 0;
    int h = 0;
    long key;
    Accident *accident;
    Vehicle *vehicle;
    Victim *victim;
    FILE *file = fopen(file_name, "r");

    if (file == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir '%s'.\n", file_name);
        return 0;
    }
    /* La première ligne doit être l'en-tête attendu, pas une ligne de données. */
    if (fgets(line, sizeof line, file) == NULL) {
        line[0] = '\0';                    
    }
    line[strcspn(line, "\r\n")] = '\0';     
    if (strcmp(line, header) != 0) {
        fprintf(stderr, "Erreur ligne 1 : en-tete absent ou incorrect.\n"
                        "Attendu : %s\n", header);
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof line, file) != NULL) {
        line_number++;
        /*
         * %6[^;] : au plus 6 caracteres jusqu'au prochain ';' (vehicle_id).
         * %c lit le caractere apres le dernier champ : ce doit etre la fin de
         * la ligne (sinon il y a un champ en trop ou du texte apres le nombre).
         */
        field_count = sscanf(line, "%d;%d;%6[^;];%d;%d;%d;%d;%d;%d%c", &year,
                           &collision_id, vehicle_id, &location, &user_type,
                           &severity, &gender, &birth_year, &purpose, &end);
        if (field_count < 9 || (field_count == 10 && end != '\n' && end != '\r')) {
            fprintf(stderr, "Erreur ligne %d : 9 champs separes par des ';' attendus "
                            "(nombres, sauf vehicle_id de 6 caracteres au plus).\n",
                    line_number);
            fclose(file);
            return 0;
        }

        
        /* Chaque ligne correspond à une personne impliquée. On retrouve d'abord
         * son accident ; s'il n'existe pas encore, on l'ajoute dans l'AVL.
         */
        key = make_key(year, collision_id);
        accident = find_accident(*root, key);
        if (accident == NULL) {
            *root = insert_accident(*root, key, &h);    
            accident = find_accident(*root, key);       
            accident_count++;
        }

        
        /* Dans cet accident, on retrouve le véhicule de la ligne ou on le crée. */
        vehicle = NULL;
        if (accident != NULL) {
            vehicle = find_or_add_vehicle(accident, vehicle_id);
        }
        victim = NULL;
        if (vehicle != NULL) {
            victim = malloc(sizeof(Victim));
        }
        if (victim == NULL) {
            fprintf(stderr, "Erreur ligne %d : memoire insuffisante.\n", line_number);
            fclose(file);
            return 0;
        }

       
        /* Une ligne CSV devient un maillon dans la liste des victimes du véhicule. */
        victim->user_type = user_type;
        victim->gender = gender;
        victim->severity = severity;
        /* On ne calcule l'âge que si l'année de naissance est renseignée
         * et ne se situe pas après l'année de l'accident.
         */
        if (birth_year > 0 && birth_year <= year) {
            victim->age = year - birth_year;
        } else {
            victim->age = -1;               
        }
        victim->next = vehicle->victims;
        vehicle->victims = victim;


        /* Le motif du trajet concerne le conducteur. Si plusieurs lignes
         * indiquent un conducteur pour le même véhicule, on marque le motif
         * comme indéterminé (plusieurs conducteurs).
         */
        if (user_type == 1) {
            if (purpose < 0) {
                purpose = 0;                
            }
            if (vehicle->purpose == NO_DRIVER) {
                vehicle->purpose = purpose; 
            } else {
                vehicle->purpose = SEVERAL_DRIVERS;
            }
        }
        line_count++;
    }
    fclose(file);

    if (line_count == 0) {
        fprintf(stderr, "Erreur : le fichier ne contient aucune donnee.\n");
        return 0;
    }
    printf("%d lignes valides, %d accidents.\n", line_count, accident_count);
    return 1;
}

/* ===================== Affichage ===================== */


/* Ces fonctions convertissent les codes du CSV en textes pour l'affichage. */
static const char *user_type_text(int code){
    switch (code) {
    case 1: return "conducteur";
    case 2: return "passager";
    case 3: return "pieton";
    default: return "type inconnu";
    }
}

static const char *gender_text(int code){
    switch (code) {
    case 1: return "masculin";
    case 2: return "feminin";
    default: return "genre non releve";
    }
}

static const char *severity_text(int code){
    switch (code) {
    case 1: return "indemne";
    case 2: return "tue";
    case 3: return "blesse grave";
    case 4: return "blesse leger";
    default: return "gravite inconnue";
    }
}

static const char *purpose_text(int code){
    switch (code) {
    case NO_DRIVER: return "non determine (aucun conducteur)";
    case SEVERAL_DRIVERS: return "non determine (plusieurs conducteurs)";
    case 0: return "non renseigne";
    case 1: return "domicile - travail";
    case 2: return "domicile - ecole";
    case 3: return "courses";
    case 4: return "deplacement professionnel";
    case 5: return "loisirs";
    default: return "autre";                
    }
}

/* Affiche les véhicules de l'accident, puis toutes les victimes de chacun. */
static void print_accident(const Accident *accident, int year, int collision_id){
    const Vehicle *vehicle;
    const Victim *victim;

    printf("\n=== Accident %08d - annee %d ===\n", collision_id, year);
    for (vehicle = accident->vehicles; vehicle != NULL; vehicle = vehicle->next) {
        printf("\nVehicule %s - motif du trajet : %s\n",
               vehicle->id, purpose_text(vehicle->purpose));
        for (victim = vehicle->victims; victim != NULL; victim = victim->next) {
            printf("  - %s, %s, ", user_type_text(victim->user_type),
                   gender_text(victim->gender));
            if (victim->age < 0) {
                printf("age inconnu, ");
            } else {
                printf("%d ans, ", victim->age);
            }
            printf("%s\n", severity_text(victim->severity));
        }
    }
}

/* ===================== Saisie au clavier ===================== */


/* Demande un entier positif ou nul. fgets évite de laisser traîner
 * des caractères de saisie dans stdin après la lecture.
 */
static int ask_number(const char *question){
    char line[64];
    int value;

    printf("%s", question);
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%d", &value) == 1 && value >= 0) {
            return value;
        }
        printf("Saisie invalide, entrez un nombre positif ou nul : ");
    }
    return -1;
}

/* ===================== Point d'entree ===================== */


/* Fonction appelée par main : charge les données, gère les recherches
 * demandées par l'utilisateur, puis libère toute la mémoire utilisée.
 */
int run_crash_data(const char *file_name){
    Accident *root = NULL;
    Accident *accident;
    int year;
    int collision_id;

    printf("Lecture de '%s'...\n", file_name);
    if (!load_file(file_name, &root)) {
        free_accidents(root);              
        return 1;
    }

    /* On peut rechercher plusieurs accidents sans recharger le fichier. */
    while (1) {
        year = ask_number("\nAnnee de l'accident (0 pour quitter) : ");
        if (year <= 0) {
            break;                         
        }
        collision_id = ask_number("Identifiant de l'accident : ");
        if (collision_id < 0) {
            break;                          
        }

        accident = NULL;
        if (collision_id < KEY_FACTOR) {    
            accident = find_accident(root, make_key(year, collision_id));
        }
        if (accident == NULL) {
            printf("Aucun accident %08d trouve pour l'annee %d.\n", collision_id, year);
        } else {
            print_accident(accident, year, collision_id);
        }
    }
    printf("\nFin du mode CRASH_DATA.\n");
    free_accidents(root);
    return 0;
}

