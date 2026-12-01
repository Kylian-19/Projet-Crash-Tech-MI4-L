#include "age_data.h"

typedef struct Victime {
  struct Victime* suivant;
  int age;
  int user_type;
  int gender;
  int severity;
}Victime;

typedef struct Vehicule {
  struct Vehicule* suivant;
  Victime* victime;
  char id[4];
  int purpose;
}Vehicule;

typedef struct Accident {
  struct Accident* fg;
  struct Accident* fd;
  Vehicule* vehicule;
  char Accident_id[13];
  int h; // facteur d'équilibre AVL
}Accident;

return run_crash_data(*a[2]);

