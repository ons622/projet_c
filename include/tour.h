#ifndef TOUR_H
#define TOUR_H

#include "common.h"

typedef enum { 
    PRIO_URGENCE = 1, 
    PRIO_CARBURANT = 2, 
    PRIO_NORMALE = 3 
} Priorite; 

typedef struct DemandePiste { 
    char numeroVol[MAX_NUM_VOL]; 
    Priorite priorite; 
    int heureDemande; /* minutes depuis minuit */ 
    struct DemandePiste *suivant; 
} DemandePiste; 

typedef struct { 
    DemandePiste *atterrissages; /* liste triée */ 
    DemandePiste *teteDecollage; /* FIFO : tête */ 
    DemandePiste *queueDecollage; /* FIFO : queue */ 
    int nbDecollagesEnAttente; 
} Tour; 

/* Prototypes des fonctions de la tour de contrôle */
void tour_initialiser(Tour *tour);
int tour_demanderAtterrissage(Tour *tour, const char *numeroVol, Priorite prio, int heure);
int tour_demanderDecollage(Tour *tour, const char *numeroVol);
int tour_autoriserProchain(Tour *tour);
void tour_afficher(Tour *tour);
void tour_liberer(Tour *tour);

#endif