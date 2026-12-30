#ifndef CABINE_H
#define CABINE_H

#include "common.h"

typedef enum {
    ECONOMIE,
    BUSINESS
} Classe;


typedef struct {
    int occupe;     
    int idPassager; 
    Classe classe;
} Siege;


typedef struct {
    char numeroVol[MAX_NUM_VOL];
    int nbRangees;
    int nbColonnes;
    Siege **sieges;  
} Cabine;

typedef enum {
    AVION_PETIT,    
    AVION_MOYEN,   
    AVION_GRAND       
} TypeAvion;

Cabine* cabine_creer(const char *numeroVol, TypeAvion type);
void cabine_afficher(const Cabine *cabine);
int cabine_reserver(Cabine *cabine, const char *codeSiege, int idPassager);
int cabine_annuler(Cabine *cabine, const char *codeSiege);
float cabine_tauxRemplissage(const Cabine *cabine);
void cabine_liberer(Cabine *cabine);

#endif