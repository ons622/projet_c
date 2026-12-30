#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#include "common.h"
#include "vol.h"

/* Un vol termine = une entree dans l'historique */
typedef struct {
    char numeroVol[MAX_NUM_VOL];
    int jourSemaine;              /* 0 = lundi ... 6 = dimanche */
    int heurePrevue;              /* depart prevu, minutes depuis minuit */
    int retardMinutes;
    int nbReserves;               /* passagers qui ont reserve */
    int nbAbsents;                /* passagers qui ne sont pas venus */
} EntreeHistorique;

int historique_enregistrer(const Vol *vol, int nbReserves, int nbAbsents,
                           const char *cheminFichier);
int historique_charger(const char *cheminFichier);

int historique_nombre(void);
const EntreeHistorique* historique_obtenir(int indice);

/* Les deux renvoient -1 si le vol n'a pas d'historique */
int historique_tauxAbsence(const char *numeroVol);
int historique_retardMoyen(const char *numeroVol);

void historique_afficherVol(const char *numeroVol);

void historique_liberer(void);

#endif