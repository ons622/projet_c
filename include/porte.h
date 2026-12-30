#ifndef PORTE_H
#define PORTE_H

#include "common.h"
#include "vol.h"

#define DUREE_OCCUPATION 45   /* la porte est prise 45 min avant le depart */

typedef struct Creneau {
    Date date;
    int debut;                    /* minutes depuis minuit, inclus */
    int fin;                      /* minutes depuis minuit, exclu */
    char numeroVol[MAX_NUM_VOL];
    struct Creneau *suivant;
} Creneau;

typedef struct {
    int id;                       /* 1, 2, 3... */
    Creneau *creneaux;            /* liste triee par date et debut */
    int nbUtilisations;
} Porte;

int porte_initialiser(int nbPortes);
Porte* porte_rechercher(int id);
int porte_estLibre(const Porte *porte, Date date, int debut, int fin);

int porte_affecterAuto(Vol *vol);
int porte_affecterManuelle(Vol *vol, int idPorte);
int porte_liberer(Vol *vol);

void porte_afficherPlanning(Date date);

int porte_sauvegarder(const char *cheminFichier);
int porte_charger(const char *cheminFichier);

void porte_libererTout(void);

#endif