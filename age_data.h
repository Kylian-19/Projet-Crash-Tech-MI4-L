#ifndef AGE_DATA_H
#define AGE_DATA_H

#define USER_TYPE 3 // conducteur, passager, pieton 
#define GENDER 3 // masculin, féminin, autre

typedef struct Age{
    int age;               
    int count[USER_TYPE][GENDER]; // nombre de personne de l'âge que la structure représente 
    struct Age *next;                         
}Age;

int run_age_date(const char *filename);

#endif
