#ifndef AUTH_H
#define AUTH_H

#include "common.h"

#define MAX_LOGIN 30
#define TAILLE_SEL 17       
#define MAX_USERS 50        

typedef struct {
    char login[MAX_LOGIN];
    char sel[TAILLE_SEL];
    unsigned long hash;    
    Role role;              
    int essaisRates;        
} Utilisateur;

void auth_genererSel(char *sel, int taille);

unsigned long auth_hash(const char *sel, const char *mdp);

int auth_creerUtilisateur(const char *login, const char *mdp, Role role);

int auth_sauvegarder(const char *cheminFichier);
int auth_charger(const char *cheminFichier);

int auth_connexion(const char *login, const char *mdp);


Utilisateur* auth_utilisateurCourant(void);

#endif