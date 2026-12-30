#ifndef VOL_H
#define VOL_H

#include "common.h"

typedef enum {
    PREVU,
    EMBARQUEMENT,
    PARTI,
    ARRIVE,
    ANNULE
} StatutVol;

typedef enum {
    AVION_PETIT,
    AVION_MOYEN,
    AVION_GRAND
} TypeAvion;

typedef struct Vol {
    char numero[MAX_NUM_VOL];     /* ex. "TU712", unique */
    char origine[4];              /* code aeroport, ex. "TUN" */
    char destination[4];          /* code aeroport, ex. "CDG" */
    Date date;
    int depart;                   /* minutes depuis minuit : 10h30 = 630 */
    int arrivee;                  /* minutes depuis minuit */
    TypeAvion typeAvion;
    int idPorte;                  /* -1 = pas encore de porte */
    long prixBase;                /* en millimes */
    long capaciteSouteGrammes;
    int retardMinutes;
    StatutVol statut;
    struct Vol *suivant;
} Vol;

/* Les fonctions int renvoient 0 si tout va bien, une valeur negative sinon */

Vol* vol_creer(const char *numero, const char *origine, const char *destination,
               Date date, int depart, int arrivee, TypeAvion typeAvion,
               long prixBase, long capaciteSouteGrammes);

int vol_ajouter(Vol *nouveau);

Vol* vol_rechercher(const char *numero);
Vol* vol_premier(void);

int vol_modifier(const char *numero, int depart, int arrivee, long prixBase);
int vol_annuler(const char *numero);

void vol_afficherTous(void);

int vol_sauvegarder(const char *cheminFichier);
int vol_charger(const char *cheminFichier);

void vol_liberer(void);

#endif