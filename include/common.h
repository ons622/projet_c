#ifndef COMMON_H
#define COMMON_H

#define MAX_NOM 50
#define MAX_NUM_VOL 8
#define MAX_PASSEPORT 12

typedef enum { 
    ROLE_ADMIN, 
    ROLE_CONTROLEUR, 
    ROLE_AGENT 
} Role;

typedef struct { 
    int jour;
    int mois;
    int annee; 
} Date;

#endif