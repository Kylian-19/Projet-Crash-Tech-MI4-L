#ifndef AGE_DATA_H
#define AGE_DATA_H

#define USER_TYPE 3 // conducteur, passager, pieton 
#define GENDER 3 // masculin, féminin, autre
#define AGE_MAX 128 // si t'as plus de 128 ans vsy toi
#define MIN 0
#define MAX 3

#define LINE 128
#define FEATURES 9

#define BAR 50 // longueur maximale d'une barre en caractères

typedef struct Age{
    int age;               
    int count[USER_TYPE][GENDER]; // nombre de personne de l'âge que la structure représente 
    struct Age *next;                         
}Age;

int run_age_data(const char *nom_fichier); //!!! à modifier nom fichier faut tout mettre en anglais 

#endif
