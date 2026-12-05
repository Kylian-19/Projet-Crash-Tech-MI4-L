#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//#include "crashTech YEAR_DATA data.h"

/*typedef struct accident{

    int year;
    long collision_id;
    char car_id;
    int loc;
    int user;
    int severity;
    int gender;
    int birth;
    int purpose; 


} Accident; */

typedef struct stat{

    int indemne;
    int tue;
    int blesse_grave;
    int blesse_léger;
    int nb_accident;

} Stat;

typedef enum {champs_indemne, champs_tue, champs_blesse_grave, champs_blesse_leger, champs_nb_accident} Champs;

/*int severity (int i, Stat tab[i]){
  

    if(severity == 1){
        tab[i].indemne++;
        return indemne;
    }
    else if(severity == 2){
        tab[i].tue++;
        return tue;
    }
    else if(severity == 3){
        tab[i].blesse_grave++;
        return blesse_grave;
    }
    else if(severity == 4){
        tab[i].blesse_léger+;
        return blesse_léger;
    }
    else{
        printf("il y a un problème dans le tri de sévérité");
        exit(1);
    }
}*/


void se_verity (int i, Stat tab[], int severity){

    if(severity == 1){
        tab[i].indemne++;
    }
    else if(severity == 2){
        tab[i].tue++;
    }
    else if(severity == 3){
        tab[i].blesse_grave++;
    }
    else if(severity == 4){
        tab[i].blesse_léger++;
    }
    else{
        printf("il y a un problème dans le tri de sévérité");
        exit(1);
    }
}

int max(int a,int b){
    if(a>=b){
        b=a;
    }
    return b;
}

int min(int a,int b){
    if(a<=b){
        b=a;
    }
    return b;
}

void nombre_accident (Stat tab[], int taille_tab, FILE * f, int year, int collision_id, int car_id, int loc, int user, int severity, int gender, int birth, int purpose, int i){

    

    while (fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&year,&collision_id,&car_id,&loc,&user,&severity,&gender,&birth,&purpose) == 9){
        i = year-2005;
        tab[i].nb_accident = max(collision_id,tab[i].nb_accident);
        se_verity(i, tab,severity);
        taille_tab = max(year,taille_tab);
    } 
}

static int valeur(Stat tab[], int i, Champs c){
    
    switch(c){
        case champs_nb_accident: return tab[i].nb_accident;
        case champs_blesse_leger: return tab[i].blesse_léger;
        case champs_blesse_grave: return tab[i].blesse_grave;
        case champs_tue: return tab[i].tue;
        case champs_indemne: return tab[i].indemne;
    }
    return 0;
}

int pire_année(Stat tab[], int taille_actuelle, int taille_tab, Champs c){
    int i;
    i=max(valeur(tab,taille_actuelle, c), valeur(tab,taille_actuelle+1, c));
    if (i==valeur(tab,taille_actuelle, c)){
        return taille_actuelle + taille_tab;
    }
    else if(i==valeur(tab,taille_actuelle+1, c)){
        return taille_actuelle + taille_tab+1;
    }
    else {
        printf ("il y a un problème dans pire_année");
    }
}

int meilleur_année(Stat tab[], int taille_actuelle, int taille_tab, Champs c){
    int i;
    i=min(valeur(tab,taille_actuelle, c), valeur(tab,taille_actuelle+1, c));
    if (i==valeur(tab,taille_actuelle, c)){
        return taille_actuelle + taille_tab;
    }
    else if(i==valeur(tab,taille_actuelle+1, c)){
        return taille_actuelle + taille_tab+1;
    }
    else {
        printf ("il y a un problème dans meilleur_année");
    }
}

/*void pireoumeilleurannée (Stat tab[], int taille_tab, int pire_année, int meilleur_année, int année_minimum){
    
    for(int k=0; k<taille_tab; k++){
            
        pire_année = pire_année(tab,k, année_minimum );
        meilleur_année = int meilleur_année(tab, k, année_minimum);
    }
    
    
}*/

void pire_meilleur(int choix, Stat tab[], int taille_tab, int pireannée, int meilleurannée, int recommencer, int année_minimum, Champs c){

        printf("Veux tu visualiser la meilleure et pire année? \n Si oui, appuyé 1 pour trier par le nombre d'accident, 2 par le nombre de bléssés legers, 3 par les bléssés grâves, 4 par les morts, 5 par le nombres de personnes indemnes");
        scanf("%d",&choix);

        if(choix==1){
            
            for (int k=0; k<taille_tab-1; k++){
                pireannée = pire_année(tab,k, année_minimum,champs_nb_accident );
                meilleurannée = meilleur_année(tab, k, année_minimum, champs_nb_accident);
            }
            printf("la pire: %d\nla meilleure: %d\n",pire_année,meilleur_année);


        }
        else if(choix==2){

            for (int k=0; k<taille_tab-1; k++){
                pireannée = pire_année(tab,k, année_minimum, champs_blesse_leger);
                meilleurannée = meilleur_année(tab, k, année_minimum, champs_blesse_leger);
            }
        printf("la pire: %d\nla meilleure: %d\n",pire_année,meilleur_année);

                

        }
        else if(choix==3){
        
            for (int k=0; k<taille_tab-1; k++){
                pireannée = pire_année(tab,k, année_minimum, champs_blesse_grave);
                meilleurannée = meilleur_année(tab, k, année_minimum, champs_blesse_grave);
            }
        printf("la pire: %d\nla meilleure: %d\n",pire_année,meilleur_année);
                   
    }
    else if(choix==4){
        
            for (int k=0; k<taille_tab-1; k++){
                pireannée = pire_année(tab,k, année_minimum, champs_tue);
                meilleurannée = meilleur_année(tab, k, année_minimum, champs_tue);
            }
        printf("la pire: %d\nla meilleure: %d\n",pire_année,meilleur_année);
                   
        }
        else if(choix==5){
        
            for (int k=0; k<taille_tab-1; k++){
                pireannée = pire_année(tab,k, année_minimum, champs_indemne);
                meilleurannée = meilleur_année(tab, k, année_minimum, champs_indemne);
            }
                printf("la pire: %d\nla meilleure: %d\n",pire_année,meilleur_année);

        }
        else{
            printf("refais tu a donné un mauvais chiffre");
            choix=recommencer;
        }
    }

void tu_veux_comparer(int choix, Stat tab[], int taille_tab, int pire_année, int meilleur_année, int recommencer, int année_min, Champs c){

    while(choix==recommencer){

        while(choix==recommencer){

            pire_meilleur (choix, tab, taille_tab, pire_année, meilleur_année, recommencer, année_min,c);
        }

    printf("veux tu regarder d'autres données? si oui tape %d\n.", &recommencer);
    scanf("%d",&choix);
    }
    }


int main(){

    int year;
    int collision_id;
    int car_id;
    int loc;
    int user;
    int severity;
    int gender;
    int birth;
    int purpose;
    Stat tab[20];
    Champs c;
    int année_min=2005;
    int i = year-année_min;
    int pire_année;
    int meilleur_année;
    int choix;
    int recommencer;
    int taille_tab=20; // au cas ou c'est plus que 20??


printf("Bonjour vous avez choisi les statistiques d''acidents par année: le nombre total par année d'accident et de victime bléssée indemne ou morte.\n\n");

   FILE * f= fopen("cy_crash_tech_small_sorted.csv","r");
   if(f==NULL){
    printf(" erreur ouverture fichier\n");
    exit(1);

   }
    char temp[1000];
    fgets(temp, 999, f);

   nombre_accident(tab, taille_tab, f, year, collision_id, car_id, loc, user, severity, gender, birth, purpose, i);

   for(int k=0; k<taille_tab; k++){
    year=k+2005;
    printf("\n\nnombre accident en %d : %d\n", year, tab[k].nb_accident);
   }

    recommencer=7; //peut être changé si on veut
    choix=recommencer;

    tu_veux_comparer (choix, tab, taille_tab, pire_année, meilleur_année, recommencer, année_min,c);

    return 0;
}
