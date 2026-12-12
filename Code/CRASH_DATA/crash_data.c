/*
 * Mode CRASH_DATA : les accidents sont ranges dans un AVL (cle : annee et
 * collision_id). Chaque accident a une liste chainee de vehicules, et chaque
 * vehicule une liste chainee de victimes.
 * le programme recherche des accidents (annee 0 pour quitter).
 * En cas d'erreur de chargement, run_crash_data retourne 1.
 */
#include <stdlib.h>
#include <stdio.h>
//#include "crashTech YEAR_DATA data.h"

#define FIRST_YEAR 2005
#define YEAR_COUNT 20
#define LAST_YEAR (FIRST_YEAR + YEAR_COUNT - 1)
#define LINE_SIZE 1000

typedef struct stat{

    int uninjured;
    int killed;
    int seriously_injured;
    int slightly_injured;
    int accident_count;
    int unknown;

} Stat;

typedef enum {field_uninjured, field_killed, field_seriously_injured, field_slightly_injured, field_accident_count, field_unknown} Field;


// Lit un nombre entier au clavier, et redemande tant que la saisie n'en est pas un
static int read_int(void){
    char line[100];
    int value;

    while (fgets(line, sizeof line, stdin) != NULL){
        if (sscanf(line, "%d", &value) == 1){
            return value;
        }
        printf("\nIl faut taper un nombre.\nTon choix : ");
    }
    exit(0);
}

// Demande une annee jusqu'a en avoir une valide
static int ask_year(const char *question){
    printf("%s", question);
    int year = read_int();

    while (year < FIRST_YEAR || year > LAST_YEAR){
        printf("\nChoisis une année entre %d et %d.\n%s", FIRST_YEAR, LAST_YEAR, question);
        year = read_int();
    }
    return year;
}

// Demande un intervalle, et le remet dans l'ordre si besoin
static void ask_interval(int *start_year, int *end_year){
    printf("\nQuel intervalle choisis-tu ?\n");
    *start_year = ask_year("Année de début : ");
    *end_year = ask_year("Année de fin : ");

    if (*start_year > *end_year){
        int tmp = *start_year;
        *start_year = *end_year;
        *end_year = tmp;
    }
}


void count_severity(Stat *stat, int severity){

    if (severity == 1){
        stat->uninjured++;
    }
    else if (severity == 2){
        stat->killed++;
    }
    else if (severity == 3){
        stat->seriously_injured++;
    }
    else if (severity == 4){
        stat->slightly_injured++;
    }
    else{
        stat->unknown++;
    }
}

int max(int a, int b){
    return a >= b ? a : b;
}


void read_accidents(Stat stats[], FILE *f){
    char line[LINE_SIZE];
    int year, collision_id, location, user, severity, gender, birth, purpose;
    int skipped_lines = 0;

    fgets(line, sizeof line, f); // on saute l'en-tete

    while (fgets(line, sizeof line, f) != NULL){
        // l'identifiant du vehicule (ex : A01) est du texte : on le saute avec %*[^;]
        if (sscanf(line, "%d;%d;%*[^;];%d;%d;%d;%d;%d;%d", &year, &collision_id, &location, &user,
                   &severity, &gender, &birth, &purpose) != 8
            || year < FIRST_YEAR || year > LAST_YEAR){
            skipped_lines++;
            continue;
        }
        int i = year - FIRST_YEAR;
        stats[i].accident_count = max(collision_id, stats[i].accident_count);
        count_severity(&stats[i], severity);
    }

    if (skipped_lines > 0){
        printf("\nAttention : %d ligne(s) illisible(s) ou hors période ignorée(s).\n", skipped_lines);
    }
}

static void print_year(Stat stats[], int year){
    Stat s = stats[year - FIRST_YEAR];

    printf("\n===== ANNÉE %d =====\n"
           "Nombre d'accidents : %d\n", year, s.accident_count);

    printf("\n  - Blessés légers : %d\n"
           "  - Blessés graves : %d\n"
           "  - Tués : %d\n"
           "  - Indemnes : %d\n"
           "  - Gravité inconnue : %d\n\n",
           s.slightly_injured, s.seriously_injured, s.killed, s.uninjured, s.unknown);
}

void show_yearly_stats(Stat stats[]){
    int choice = 0;

    while (choice < 1 || choice > 3){
        printf("\n----- QUELLES ANNÉES VEUX-TU VOIR ? -----\n\n"
               "  - Si tu veux une année précise, tape 1\n"
               "  - Si tu veux un intervalle d'années, tape 2\n"
               "  - Si tu veux toutes les années, tape 3\n\n"
               "Ton choix : ");
        choice = read_int();

        if (choice < 1 || choice > 3){
            printf("\nMauvais chiffre, recommence.\n");
        }
    }

    int start_year = FIRST_YEAR;
    int end_year = LAST_YEAR;

    if (choice == 1){
        start_year = ask_year("\nQuelle année choisis-tu ? ");
        end_year = start_year;
    }
    else if (choice == 2){
        ask_interval(&start_year, &end_year);
    }

    for (int year = start_year; year <= end_year; year++){
        print_year(stats, year);
    }
}

static int get_value(Stat stats[], int i, Field field){

    switch (field){
        case field_accident_count: return stats[i].accident_count;
        case field_slightly_injured: return stats[i].slightly_injured;
        case field_seriously_injured: return stats[i].seriously_injured;
        case field_killed: return stats[i].killed;
        case field_uninjured: return stats[i].uninjured;
        case field_unknown: return stats[i].unknown;
    }
    return 0;
}

// Une annee sans aucune ligne dans le fichier ne doit pas compter comme la meilleure
static int has_data(Stat s){
    return s.uninjured + s.killed + s.seriously_injured + s.slightly_injured + s.unknown > 0;
}

// Renvoie l'indice (pas l'annee) de la plus grande valeur, ou -1 s'il n'y a aucune donnee
static int highest_index(Stat stats[], int start, int end, Field field){
    int highest = -1;
    for (int k = start; k <= end; k++){
        if (has_data(stats[k]) && (highest == -1 || get_value(stats, k, field) > get_value(stats, highest, field))){
            highest = k;
        }
    }
    return highest;
}

static int lowest_index(Stat stats[], int start, int end, Field field){
    int lowest = -1;
    for (int k = start; k <= end; k++){
        if (has_data(stats[k]) && (lowest == -1 || get_value(stats, k, field) < get_value(stats, lowest, field))){
            lowest = k;
        }
    }
    return lowest;
}

void show_worst_and_best(Stat stats[], int start_year, int end_year){
    int choice = 0;

    while (choice < 1 || choice > 7){
        printf("\n----- MEILLEURE ET PIRE ANNÉE -----\n\n"
               "Sur quel critère veux-tu comparer ?\n\n"
               "  - Si tu veux trier par nombre d'accidents, tape 1\n"
               "  - Si tu veux trier par blessés légers, tape 2\n"
               "  - Si tu veux trier par blessés graves, tape 3\n"
               "  - Si tu veux trier par nombre de tués, tape 4\n"
               "  - Si tu veux trier par personnes indemnes, tape 5\n"
               "  - Si tu veux trier par gravité inconnue, tape 6\n"
               "  - Si tu veux revenir en arrière, tape 7\n\n"
               "Ton choix : ");
        choice = read_int();

        if (choice < 1 || choice > 7){
            printf("\nMauvais chiffre, recommence.\n");
        }
    }

    if (choice == 7){
        return;
    }

    const Field fields[] = {field_accident_count, field_slightly_injured, field_seriously_injured,
                            field_killed, field_uninjured, field_unknown};
    Field field = fields[choice - 1];

    int highest = highest_index(stats, start_year - FIRST_YEAR, end_year - FIRST_YEAR, field);
    int lowest = lowest_index(stats, start_year - FIRST_YEAR, end_year - FIRST_YEAR, field);

    if (highest == -1){
        printf("\nAucune donnée sur cette période.\n");
        return;
    }

    // Beaucoup d'indemnes, c'est positif : on inverse pire et meilleure
    int worst = (field == field_uninjured) ? lowest : highest;
    int best = (field == field_uninjured) ? highest : lowest;

    printf("\n  - La pire année : %d\n"
           "  - La meilleure année : %d\n\n", FIRST_YEAR + worst, FIRST_YEAR + best);
}

void compare_years(Stat stats[]){
    while (1){
        printf("\n----- COMPARAISON DES ANNÉES -----\n\n"
               "  - Si tu veux quitter, tape 1\n"
               "  - Si tu veux comparer un intervalle d'années, tape 2\n"
               "  - Si tu veux comparer toutes les années, tape 3\n\n"
               "Ton choix : ");
        int choice = read_int();

        int start_year = FIRST_YEAR;
        int end_year = LAST_YEAR;

        if (choice == 1){
            return;
        }
        else if (choice == 2){
            ask_interval(&start_year, &end_year);
        }
        else if (choice != 3){
            printf("\nMauvais chiffre, recommence.\n");
            continue;
        }

        show_worst_and_best(stats, start_year, end_year);
    }
}


int run_year_data(const char *filename){
    Stat stats[YEAR_COUNT] = {0};

    printf("\n=== STATISTIQUES D'ACCIDENTS PAR ANNÉE ===\n"
           "Pour chaque année, tu peux voir :\n"
           "  - le nombre total d'accidents\n"
           "  - le nombre de victimes blessées, tuées ou indemnes\n\n");

    FILE *f = fopen(filename, "r");
    if (f == NULL){
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        exit(1);
    }

    read_accidents(stats, f);
    fclose(f);

    int again = 1;
    while (again == 1){
        show_yearly_stats(stats);

        printf("\nVeux-tu regarder d'autres années ?\n\n"
               "  - Si oui, tape 1\n"
               "  - Sinon, tape n'importe quel autre chiffre\n\n"
               "Ton choix : ");
        again = read_int();
    }

    compare_years(stats);
    return 0;
}
