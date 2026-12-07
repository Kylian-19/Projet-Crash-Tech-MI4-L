#ifndef CRASH_DATA_H
#define CRASH_DATA_H


#define KEY_FACTOR 100000000


#define NO_DRIVER (-1)              
#define SEVERAL_DRIVERS (-2)       



/* Une victime : maillon de la liste des victimes d'un vehicule. */
typedef struct Victim {
    struct Victim *next;
    short age;                 
    char user_type;             
    char gender;               
    char severity;              
} Victim;

/* Un vehicule : maillon de la liste des vehicules d'un accident. */
typedef struct Vehicle {
    struct Vehicle *next;
    Victim *victims;            
    char id[7];                 
    signed char purpose;        
} Vehicle;

/* Un accident : noeud de l'AVL. */
typedef struct Accident {
    long key;                  
    struct Accident *left;
    struct Accident *right;
    Vehicle *vehicles;          
    int balance;                
} Accident;


int run_crash_data(const char *file_name);

#endif
