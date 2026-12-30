#ifndef PASSAGER_H
#define PASSAGER_H

#include "common.h"

typedef struct Passager {
    int id;                           
    char passeport[MAX_PASSEPORT];    
    char nom[MAX_NOM];
    char prenom[MAX_NOM];
    char numeroVol[MAX_NUM_VOL];     
    int rangee, colonne;            
    long prixPaye;                   
    int enregistre;                  
    struct Passager *suivant;
} Passager;

Passager* passager_creer(const char *passeport, const char *nom, const char *prenom, const char *numVol, long prix);

int passager_ajouter(Passager **liste, Passager *nouveau);

Passager* passager_rechercherParId(Passager *liste, int id);
Passager* passager_rechercherParPasseport(Passager *liste, const char *passeport);

void passager_afficherParVol(Passager *liste, const char *numVol);

int passager_modifier(Passager *p, const char *nom, const char *prenom);

void passager_liberer(Passager **liste);

int passager_sauvegarder(Passager *liste, const char *cheminFichier);
int passager_charger(Passager **liste, const char *cheminFichier);

#endif