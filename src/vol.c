#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/vol.h"
#include "../include/porte.h"

static Vol *listeVols = NULL;   /* debut de la liste, visible seulement ici */

static const char *nomsStatut[] = {
    "PREVU", "EMBARQUEMENT", "PARTI", "ARRIVE", "ANNULE"
};

/* 1 si les heures sont correctes, 0 sinon */
static int heuresValides(int depart, int arrivee) {
    return depart >= 0 && arrivee <= 1439 && depart < arrivee;
}

/* 1 si le vol a part avant le vol b, 0 sinon */
static int partAvant(const Vol *a, const Vol *b) {
    if (a->date.annee != b->date.annee) return a->date.annee < b->date.annee;
    if (a->date.mois != b->date.mois) return a->date.mois < b->date.mois;
    if (a->date.jour != b->date.jour) return a->date.jour < b->date.jour;
    return a->depart < b->depart;
}

/* Met le vol a sa place : la liste reste triee par date et heure */
static void insererTrie(Vol *v) {
    if (listeVols == NULL || partAvant(v, listeVols)) {
        v->suivant = listeVols;
        listeVols = v;
        return;
    }
    Vol *courant = listeVols;
    while (courant->suivant != NULL && !partAvant(v, courant->suivant)) {
        courant = courant->suivant;
    }
    v->suivant = courant->suivant;
    courant->suivant = v;
}

/* Sort le vol de la liste, sans liberer sa memoire */
static void detacher(Vol *v) {
    if (listeVols == v) {
        listeVols = v->suivant;
    } else {
        Vol *courant = listeVols;
        while (courant != NULL && courant->suivant != v) {
            courant = courant->suivant;
        }
        if (courant != NULL) courant->suivant = v->suivant;
    }
    v->suivant = NULL;
}

Vol* vol_creer(const char *numero, const char *origine, const char *destination,
               Date date, int depart, int arrivee, TypeAvion typeAvion,
               long prixBase, long capaciteSouteGrammes) {
    if (strlen(numero) == 0 || strlen(numero) >= MAX_NUM_VOL
        || strlen(origine) != 3 || strlen(destination) != 3) {
        printf("[Erreur] Numero de vol ou code aeroport invalide !\n");
        return NULL;
    }

    Vol *nouveau = malloc(sizeof(Vol));
    if (nouveau == NULL) {
        printf("[Erreur] Echec d'allocation memoire pour le vol !\n");
        return NULL;
    }

    strcpy(nouveau->numero, numero);
    strcpy(nouveau->origine, origine);
    strcpy(nouveau->destination, destination);
    nouveau->date = date;
    nouveau->depart = depart;
    nouveau->arrivee = arrivee;
    nouveau->typeAvion = typeAvion;
    nouveau->idPorte = -1;
    nouveau->prixBase = prixBase;
    nouveau->capaciteSouteGrammes = capaciteSouteGrammes;
    nouveau->retardMinutes = 0;
    nouveau->statut = PREVU;
    nouveau->suivant = NULL;
    return nouveau;
}

Vol* vol_premier(void) {
    return listeVols;
}

Vol* vol_rechercher(const char *numero) {
    Vol *courant = listeVols;
    while (courant != NULL) {
        if (strcmp(courant->numero, numero) == 0) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

/* 0 = ajoute, -1 = vol invalide, -2 = numero deja utilise */
int vol_ajouter(Vol *nouveau) {
    if (nouveau == NULL) return -1;
    if (!heuresValides(nouveau->depart, nouveau->arrivee)) {
        printf("[Erreur] Vol %s : l'arrivee doit etre apres le depart, le meme jour !\n",
               nouveau->numero);
        free(nouveau);
        return -1;
    }
    if (vol_rechercher(nouveau->numero) != NULL) {
        printf("[Erreur] Le vol %s existe deja !\n", nouveau->numero);
        free(nouveau);
        return -2;
    }
    insererTrie(nouveau);
    return 0;
}

/* 0 = modifie, -1 = vol introuvable, -2 = heures invalides */
int vol_modifier(const char *numero, int depart, int arrivee, long prixBase) {
    Vol *v = vol_rechercher(numero);
    if (v == NULL) return -1;
    if (!heuresValides(depart, arrivee)) return -2;

    if (v->depart != depart) porte_liberer(v);
    detacher(v);
    v->depart = depart;
    v->arrivee = arrivee;
    v->prixBase = prixBase;
    insererTrie(v);
    return 0;
}

/* 0 = annule, -1 = vol introuvable, -2 = vol deja parti */
int vol_annuler(const char *numero) {
    Vol *v = vol_rechercher(numero);
    if (v == NULL) return -1;
    if (v->statut == PARTI || v->statut == ARRIVE) return -2;
    v->statut = ANNULE;
    porte_liberer(v);
    /* Plus tard : appeler cabine_liberer ici */
    return 0;
}

void vol_afficherTous(void) {
    printf("\n%-8s | %-9s | %-10s | %-6s | %-7s | %-12s\n",
           "Vol", "Trajet", "Date", "Depart", "Arrivee", "Statut");
    printf("-----------------------------------------------------------------\n");
    if (listeVols == NULL) printf("Aucun vol.\n");

    for (Vol *v = listeVols; v != NULL; v = v->suivant) {
        printf("%-8s | %s - %s | %02d/%02d/%04d | %02d:%02d  | %02d:%02d   | %-12s\n",
               v->numero, v->origine, v->destination,
               v->date.jour, v->date.mois, v->date.annee,
               v->depart / 60, v->depart % 60,
               v->arrivee / 60, v->arrivee % 60,
               nomsStatut[v->statut]);
    }
}

int vol_sauvegarder(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "w");
    if (f == NULL) {
        printf("[Erreur] Impossible d'ecrire dans %s !\n", cheminFichier);
        return -1;
    }
    for (Vol *v = listeVols; v != NULL; v = v->suivant) {
        fprintf(f, "%s;%s;%s;%d;%d;%d;%d;%d;%d;%d;%ld;%ld;%d;%d\n",
                v->numero, v->origine, v->destination,
                v->date.jour, v->date.mois, v->date.annee,
                v->depart, v->arrivee, (int)v->typeAvion, v->idPorte,
                v->prixBase, v->capaciteSouteGrammes,
                v->retardMinutes, (int)v->statut);
    }
    fclose(f);
    return 0;
}

int vol_charger(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "r");
    if (f == NULL) return 0;   /* premier lancement : pas encore de fichier */

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        char numero[MAX_NUM_VOL], origine[4], destination[4];
        Date date;
        int depart, arrivee, type, porte, retard, statut;
        long prix, soute;

        int lus = sscanf(ligne, "%7[^;];%3[^;];%3[^;];%d;%d;%d;%d;%d;%d;%d;%ld;%ld;%d;%d",
                         numero, origine, destination,
                         &date.jour, &date.mois, &date.annee,
                         &depart, &arrivee, &type, &porte,
                         &prix, &soute, &retard, &statut);
        if (lus != 14 || type < AVION_PETIT || type > AVION_GRAND
            || statut < PREVU || statut > ANNULE) {
            printf("[Erreur] Ligne ignoree dans %s\n", cheminFichier);
            continue;
        }

        Vol *v = vol_creer(numero, origine, destination, date, depart, arrivee,
                           (TypeAvion)type, prix, soute);
        if (v == NULL) continue;
        v->idPorte = porte;
        v->retardMinutes = retard;
        v->statut = (StatutVol)statut;
        vol_ajouter(v);
    }
    fclose(f);
    return 0;
}

void vol_liberer(void) {
    while (listeVols != NULL) {
        Vol *temp = listeVols;
        listeVols = listeVols->suivant;
        free(temp);
    }
}