
#ifndef CRASH_DATA_H
#define CRASH_DATA_H

/* Structure victime */
typedef struct Victime {
    struct Victime* suivant;
    int age;
    int user_type;
    int gender;
    int severity;
    int purpose;
} Victime;


/* Structure vehicule */
typedef struct Vehicule {
    struct Vehicule* suivant;
    Victime* victime;
    
    char id[4];
} Vehicule;


/* Structure accident */
typedef struct Accident {
    struct Accident* fg;
    struct Accident* fd;
    Vehicule* vehicule;
    char id[13];
    int h;
} Accident;



int run_crash_data(const char* nom_fichier);

#endif

