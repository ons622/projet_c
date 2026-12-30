#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/auth.h"
static Utilisateur utilisateurs[MAX_USERS];
static int nbUtilisateurs = 0;
static int indexUtilisateurCourant = -1;
void auth_genererSel(char *sel, int taille) {
    const char alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int len_alphabet = strlen(alphabet);

    for (int i = 0; i < taille - 1; i++) {
        sel[i] = alphabet[rand() % len_alphabet];
    }
    sel[taille - 1] = '\0';
}
///////////////////////////////////////////////////////////////////////////////////////////////
unsigned long auth_hash(const char *sel, const char *mdp) {
    unsigned long hash = 5381;
    char combine[256];

    snprintf(combine, sizeof(combine), "%s%s", sel, mdp);

    for (int i = 0; combine[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + (unsigned char)combine[i]; 
    }
    return hash;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int auth_creerUtilisateur(const char *login, const char *mdp, Role role) {
    if (nbUtilisateurs >= MAX_USERS) {
        printf("[Erreur] Nombre maximum d'utilisateurs atteint !\n");
        return -1;
    }

    for (int i = 0; i < nbUtilisateurs; i++) {
        if (strcmp(utilisateurs[i].login, login) == 0) {
            printf("[Erreur] Le login '%s' existe deja !\n", login);
            return -2;
        }
    }

    Utilisateur u;
    strncpy(u.login, login, MAX_LOGIN - 1);
    u.login[MAX_LOGIN - 1] = '\0';

    auth_genererSel(u.sel, TAILLE_SEL);
    u.hash = auth_hash(u.sel, mdp);
    u.role = role;
    u.essaisRates = 0;

    utilisateurs[nbUtilisateurs++] = u;
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int auth_sauvegarder(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "wb"); 
    if (f == NULL) {
        printf("[Erreur] Impossible de sauvegarder %s\n", cheminFichier);
        return -1;
    }

    fwrite(&nbUtilisateurs, sizeof(int), 1, f);
    fwrite(utilisateurs, sizeof(Utilisateur), nbUtilisateurs, f);

    fclose(f);
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int auth_charger(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "rb"); 
    if (f == NULL) {
        return 0;
    }

    fread(&nbUtilisateurs, sizeof(int), 1, f);
    if (nbUtilisateurs > MAX_USERS) {
        nbUtilisateurs = MAX_USERS;
    }
    fread(utilisateurs, sizeof(Utilisateur), nbUtilisateurs, f);

    fclose(f);
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int auth_connexion(const char *login, const char *mdp) {
    for (int i = 0; i < nbUtilisateurs; i++) {
        if (strcmp(utilisateurs[i].login, login) == 0) {
            if (utilisateurs[i].essaisRates >= 3) {
                printf("[Securite] Compte '%s' bloque apres 3 essais rates !\n", login);
                return -2;
            }

            unsigned long hashSaisi = auth_hash(utilisateurs[i].sel, mdp);

            if (hashSaisi == utilisateurs[i].hash) {
                utilisateurs[i].essaisRates = 0; 
                indexUtilisateurCourant = i;
                return 0; 
            } else {
                utilisateurs[i].essaisRates++;
                printf("[Erreur] Mot de passe incorrect ! (%d/3)\n", utilisateurs[i].essaisRates);
                return -1;
            }
        }
    }
    printf("[Erreur] Utilisateur '%s' introuvable !\n", login);
    return -1;
}
///////////////////////////////////////////////////////////////////////////////////////////////
Utilisateur* auth_utilisateurCourant(void) {
    if (indexUtilisateurCourant >= 0 && indexUtilisateurCourant < nbUtilisateurs) {
        return &utilisateurs[indexUtilisateurCourant];
    }
    return NULL;
}