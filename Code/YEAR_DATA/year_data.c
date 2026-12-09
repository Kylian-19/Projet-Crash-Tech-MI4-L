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
    int inconnu;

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
    /*else{
        printf("il y a un problème dans le tri de sévérité");
        exit(1);
    }*/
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


void nombre_accident (Stat tab[], int taille_tab, FILE * f, int year, int collision_id, int car_id, int loc, int user, int severity, int gender, int birth, int purpose, int i, int annee_min){

    

    (void)car_id; // l'identifiant du vehicule (ex : A01) est du texte : on le saute avec %*[^;]
    while (fscanf(f,"%d;%d;%*[^;];%d;%d;%d;%d;%d;%d",&year,&collision_id,&loc,&user,&severity,&gender,&birth,&purpose) == 8){
        i = year-annee_min;
        tab[i].nb_accident = max(collision_id,tab[i].nb_accident);
        se_verity(i, tab,severity);
        //taille_tab = max(year,taille_tab);
    } 
} 

void nombre_parannee (Stat tab[], int taille_tab, FILE * f, int year, int collision_id, int car_id, int loc, int user, int severity, int gender, int birth, int purpose, int i, int annee_min, int tmps, int tmpss){

    for(int k=0; k<taille_tab; k++){
        tab[k].nb_accident=0;
        tab[k].blesse_grave=0;
        tab[k].blesse_léger=0;
        tab[k].indemne=0;
        tab[k].tue=0;
        tab[k].inconnu=0;
    }
    int choix=0;
    int verif=1;

    nombre_accident(tab, taille_tab, f, year, collision_id, car_id, loc, user, severity, gender, birth, purpose, i, annee_min);


    while(choix==0){

    int j=0;
    printf("\nSi tu veux une annee exacte clique sur 1, si tu veux un ecart d'annee clique sur 2 si tu les veux toute clique sur 3\n\n");
    scanf("%d",&j);
    tmps=annee_min; //annee minimum si normal, on compare a annee minimum initiale pour voir
    tmpss= taille_tab+annee_min;

    if(j==1){
    printf("\n\nquelle annee choisis-tu?\n");
    scanf("%d",&tmps);
        while (tmps<annee_min || tmps>taille_tab+annee_min){
        if(tmps<annee_min ){
            printf("choisi une annee plus grande que %d",annee_min);
            printf("\n\nquelle annee choisis-tu?");
            scanf("%d",&tmps);
        }
        if(tmps> taille_tab+annee_min){
            printf("choisi une annee plus petite que %d",taille_tab+annee_min);
            printf("\n\nquelle annee choisis-tu?");
            scanf("%d",&tmps);                   
        }
    }
        tmpss=tmps;
    }

    else if(j==2){

    printf("\n\nquelle intervale choisis-tu?\n");
    scanf("%d",&tmps);
    printf("et");
    scanf("%d",&tmpss);

        while (tmps<annee_min||tmps> taille_tab+annee_min){
            printf("choisi une annee entre %d et %d",annee_min, taille_tab+annee_min);
        printf("\n\nquelle intervale choisis-tu?\n");
        scanf("%d",&tmps);
        printf("et");
        scanf("%d",&tmpss);
        }
        while (tmpss> taille_tab+annee_min || tmpss<annee_min){
            printf("choisi une annee entre %d et %d",annee_min, taille_tab+annee_min);
        printf("\n\nquelle intervale choisis-tu?\n");
        scanf("%d",&tmps);
        printf("et");
        scanf("%d",&tmpss);         
        }
    }
    else if(j==3){
        tmpss=tmpss-1;
    }

    else{
        printf("Refais tu a donné un mauvais chiffre\n");
        verif=0;
    }
    if(j==1|| j==2 || j==3){
        //printf("tmps-année_min = %d  tmpss-annee_min = %d \n ",tmps-annee_min,tmpss-annee_min);
   for(int k=tmps-annee_min; k<=tmpss-annee_min; k++){
        int y = k+annee_min;
        printf("\n\nnombre accident en %d : %d\n", y, tab[k].nb_accident);

        printf("\nNombre de blessé leger: %d\nNombre de blessé grave: %d\nNombre de tué: %d\nNombre de personne indemne: %d\nNombre de personne dont on ne connais pas la gravité de la blessure: %d\n\n", tab[k].blesse_léger, tab[k].blesse_grave,tab[k].tue,tab[k].indemne, tab[k].inconnu);
    }

    }
    choix=verif;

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

int pire_annee(Stat tab[], int taille_tab, int debut, int fin, Champs c) {
    int pire = 0;
    for (int k=debut; k<fin; k++){
        if (valeur(tab, k, c) > valeur(tab, pire, c)){
            pire = k;
        }
    }
    return pire; // indice, pas l'annee
}

int meilleure_annee(Stat tab[], int taille_tab, int debut, int fin, Champs c) {
    int meilleur = 0;
    for (int k=debut; k<fin; k++){
        if (valeur(tab, k, c) < valeur(tab, meilleur, c)){
            meilleur = k;
        }
    }
    return meilleur;
}

void pire_meilleur(int choix, Stat tab[], int taille_tab, int* pireannee, int* meilleurannee, int recommencer, int annee_minimum, Champs c, int tmps, int tmpss){
        
        Champs cc;
        while(choix==recommencer){

        printf("Veux tu visualiser la meilleure et pire annee? \n Si oui, appuyé 1 pour trier par le nombre d'accident, 2 par le nombre de bléssés legers, 3 par les bléssés grâves, 4 par les morts, 5 par le nombres de personnes indemnes\n Sinon appuie sur 6\n");
        scanf("%d",&choix);
        
        if(choix==1){

            cc=champs_nb_accident;

        }
        else if(choix==2){

            cc=champs_blesse_leger;

        }
        else if(choix==3){
        
            cc=champs_blesse_grave;

    }
    else if(choix==4){
        
        cc=champs_tue;

        }
        else if(choix==5){

        cc=champs_indemne;

        }
        else if(choix==6){
            exit(2);
        }
        else{
            printf("refais tu a donné un mauvais chiffre");
            choix=recommencer;
        }
            int debut= tmps-annee_minimum;
            int fin= tmpss-annee_minimum;
            *pireannee = annee_minimum + pire_annee(tab, annee_minimum,debut,fin, cc);
            *meilleurannee = annee_minimum + meilleure_annee(tab, annee_minimum,debut,fin, cc);

        if(choix==5){
        int *tmp = pireannee;
        pireannee = meilleurannee;
        meilleurannee = tmp;
        }

        

        printf("la pire: %d\nla meilleure: %d\n",*pireannee,*meilleurannee);
    }
}

void tu_veux_comparer(int choix, Stat tab[], int taille_tab, int pireannee, int meilleurannee, int recommencer, int annee_min, Champs c, int tmps, int tmpss){

    while(choix==recommencer){

    
    int choix2=0;
    int verif=1;

    while(choix2==0){

    int j=0;
    printf("\nSi tu veux comparer une tranche d'année clique sur 2 si tu veux toutes les comparer clique sur 3. Sinon clique 1\n\n");
    scanf("%d",&j);
    tmps=annee_min; //annee minimum si normal, on compare a annee minimum initiale pour voir
    tmpss= taille_tab+annee_min;

    if(j==2){

    printf("\n\nquelle intervale choisis-tu?\n");
    scanf("%d",&tmps);
    printf("et");
    scanf("%d",&tmpss);

        while (tmps<annee_min||tmps> taille_tab+annee_min){
            printf("choisi une annee entre %d et %d",annee_min, taille_tab+annee_min);
        printf("\n\nquelle intervale choisis-tu?\n");
        scanf("%d",&tmps);
        printf("et");
        scanf("%d",&tmpss);
        }
        while (tmpss> taille_tab+annee_min || tmpss<annee_min){
            printf("choisi une annee entre %d et %d",annee_min, taille_tab+annee_min);
        printf("\n\nquelle intervale choisis-tu?\n");
        scanf("%d",&tmps);
        printf("et");
        scanf("%d",&tmpss);         
        }
    }
    else if(j==3){
        tmpss=tmpss-1;
    }
    else if (j==1){
        verif=0;
    }

    else{
        printf("Refais tu a donné un mauvais chiffre\n");
        verif=0;
    }
    if(j==2 || j==3){

        pire_meilleur (choix, tab, taille_tab, &pireannee, &meilleurannee, recommencer, annee_min,c, tmps, tmpss);
        
    printf("veux tu regarder d'autres données? si oui tape %d, sinon clique sur n'importe quel autre chiffre\n.", recommencer);
    scanf("%d",&choix);
    verif=choix;

    }
    choix2=verif;
    }
    
    }
}



int run_year_data(const char *filename){



    int year=0;
    int collision_id=0;
    int car_id=0;
    int loc=0;
    int user=0;
    int severity=0;
    int gender=0;
    int birth=0;
    int purpose=0;
    Stat tab[20];
    Champs c=champs_nb_accident;
    int annee_min=2005;
    int i = 0;
    int pireannee=0;
    int meilleurannee=0;
    int choix=0;
    int recommencer=0;
    int taille_tab=20; // au cas ou c'est plus que 20??
    int tmps=0;
    int tmpss=0;


printf("\nBonjour vous avez choisi les statistiques d''acidents par annee: le nombre total par annee d'accident et de victime bléssée indemne ou morte.\n\n");

   FILE * f= fopen(filename,"r");
   if(f==NULL){
    printf(" erreur ouverture fichier\n");
    exit(1);

   }

    char temp[1000];
    fgets(temp, 999, f);

    printf("\non commence\n");

    int encore=1;

    while (encore==1){

    nombre_parannee (tab, taille_tab, f, year, collision_id, car_id, loc, user, severity, gender, birth, purpose, i, annee_min, tmps, tmpss);
    printf("\nVeux-tu regarder d'autres annees?\n Si oui, clique sur 1\n Sinon clique sur n'importe quel autre chiffre\n");
    scanf("%d",&encore);

    }


    recommencer=7; //peut être changé si on veut
    choix=recommencer;

    tu_veux_comparer (choix, tab, taille_tab, pireannee, meilleurannee, recommencer, annee_min,c, tmps, tmpss);

    /*for(int k=0; k<taille_tab; k++){
        free(tab[k]);
    }*/
    fclose(f);
    return 0;
}
