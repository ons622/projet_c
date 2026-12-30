#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/passager.h"

static int prochain_id = 1;

Passager* passager_creer(const char *passeport, const char *nom, const char *prenom, const char *numVol, long prix) {
    Passager *nouveau = (Passager*)malloc(sizeof(Passager));
    if (nouveau == NULL) {
        printf("[Erreur] Echec d'allocation memoire pour le passager !\n");
        return NULL;
    }

    nouveau->id = prochain_id++;
    strncpy(nouveau->passeport, passeport, MAX_PASSEPORT - 1);
    nouveau->passeport[MAX_PASSEPORT - 1] = '\0';

    strncpy(nouveau->nom, nom, MAX_NOM - 1);
    nouveau->nom[MAX_NOM - 1] = '\0';

    strncpy(nouveau->prenom, prenom, MAX_NOM - 1);
    nouveau->prenom[MAX_NOM - 1] = '\0';

    strncpy(nouveau->numeroVol, numVol, MAX_NUM_VOL - 1);
    nouveau->numeroVol[MAX_NUM_VOL - 1] = '\0';

    nouveau->prixPaye = prix;
    nouveau->rangee = -1;   
    nouveau->colonne = -1;  
    nouveau->enregistre = 0; 
    nouveau->suivant = NULL; 

    return nouveau;
}
///////////////////////////////////////////////////////////////////////////////////////////////
Passager* passager_rechercherParPasseport(Passager *liste, const char *passeport) {
    Passager *courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->passeport, passeport) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int passager_ajouter(Passager **liste, Passager *nouveau) {

    if (nouveau == NULL) return -1;
    if (passager_rechercherParPasseport(*liste, nouveau->passeport) != NULL) {
        printf("[Erreur] Le passeport '%s' existe deja dans le systeme !\n", nouveau->passeport);
        free(nouveau); 
        return -1;     
    }
    nouveau->suivant = *liste;
    *liste = nouveau;
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
Passager* passager_rechercherParId(Passager *liste, int id) {
    Passager *courant = liste;
    while (courant != NULL) {
        if (courant->id == id) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void passager_afficherParVol(Passager *liste, const char *numVol) {
    printf("\n================ PASSAGERS DU VOL %s ================\n", numVol);
    printf("%-5s | %-12s | %-20s | %-10s | %-8s\n", "ID", "Passeport", "Nom Complet", "Prix (DT)", "Check-in");
    printf("-----------------------------------------------------------------\n");
    Passager *courant = liste;
    int trouve = 0;

    while (courant != NULL) {
        if (strcmp(courant->numeroVol, numVol) == 0) {
            char nomComplet[MAX_NOM * 2];
            snprintf(nomComplet, sizeof(nomComplet), "%s %s", courant->nom, courant->prenom);

            printf("%-5d | %-12s | %-20s | %ld.%03ld DT | %-8s\n", 
                   courant->id, 
                   courant->passeport, 
                   nomComplet, 
                   courant->prixPaye / 1000, 
                   courant->prixPaye % 1000,
                   courant->enregistre ? "OUI" : "NON");
            trouve++;
        }
        courant = courant->suivant;
    }

    if (trouve == 0) {
        printf("Aucun passager enregistre sur ce vol.\n");
    }
}
///////////////////////////////////////////////////////////////////////////////////////////////
void passager_liberer(Passager **liste) {
    Passager *courant = *liste;
    while (courant != NULL) {
        Passager *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    *liste = NULL;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int passager_sauvegarder(Passager *liste, const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "w");
    if (f == NULL) {
        printf("[Erreur] Impossible d'ouvrir le fichier %s en ecriture !\n", cheminFichier);
        return -1;
    }
    Passager *c = liste;
    while (c != NULL) {
        fprintf(f, "%d;%s;%s;%s;%s;%d;%d;%ld;%d\n",
                c->id, c->passeport, c->nom, c->prenom, c->numeroVol,
                c->rangee, c->colonne, c->prixPaye, c->enregistre);
        c = c->suivant;
    }

    fclose(f);
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int passager_charger(Passager **liste, const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "r");
    if (f == NULL) {
        return 0; 
    }

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        ligne[strcspn(ligne, "\n")] = '\0';

        Passager *p = (Passager*)malloc(sizeof(Passager));
        if (p == NULL) continue;

        if (sscanf(ligne, "%d;%[^;];%[^;];%[^;];%[^;];%d;%d;%ld;%d",
                   &p->id, p->passeport, p->nom, p->prenom, p->numeroVol,
                   &p->rangee, &p->colonne, &p->prixPaye, &p->enregistre) == 9) {

            if (p->id >= prochain_id) {
                prochain_id = p->id + 1;
            }

            p->suivant = *liste;
            *liste = p;
        } else {
            free(p);
        }
    }

    fclose(f);
    return 0;
}