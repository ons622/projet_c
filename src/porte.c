#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/porte.h"

static Porte *portes = NULL;   /* tableau dynamique, visible seulement ici */
static int nombrePortes = 0;

/* 15/01/2027 devient 20270115 : deux dates se comparent comme deux nombres */
static int dateEnNombre(Date d) {
    return d.annee * 10000 + d.mois * 100 + d.jour;
}

/* 1 si les deux intervalles se croisent, 0 sinon */
static int chevauche(int debut1, int fin1, int debut2, int fin2) {
    return debut1 < fin2 && debut2 < fin1;
}

/* Heure ou le vol commence a occuper la porte */
static int debutOccupation(const Vol *vol) {
    if (vol->depart < DUREE_OCCUPATION) return 0;
    return vol->depart - DUREE_OCCUPATION;
}

void porte_libererTout(void) {
    for (int i = 0; i < nombrePortes; i++) {
        Creneau *courant = portes[i].creneaux;
        while (courant != NULL) {
            Creneau *temp = courant;
            courant = courant->suivant;
            free(temp);
        }
    }
    free(portes);
    portes = NULL;
    nombrePortes = 0;
}

int porte_initialiser(int nbPortes) {
    if (nbPortes <= 0) return -1;
    porte_libererTout();

    portes = malloc(nbPortes * sizeof(Porte));
    if (portes == NULL) {
        printf("[Erreur] Echec d'allocation memoire pour les portes !\n");
        return -1;
    }
    for (int i = 0; i < nbPortes; i++) {
        portes[i].id = i + 1;
        portes[i].creneaux = NULL;
        portes[i].nbUtilisations = 0;
    }
    nombrePortes = nbPortes;
    return 0;
}

Porte* porte_rechercher(int id) {
    if (id < 1 || id > nombrePortes) return NULL;
    return &portes[id - 1];
}

/* 1 si la porte est libre sur tout le creneau, 0 sinon */
int porte_estLibre(const Porte *porte, Date date, int debut, int fin) {
    for (Creneau *c = porte->creneaux; c != NULL; c = c->suivant) {
        if (dateEnNombre(c->date) == dateEnNombre(date)
            && chevauche(debut, fin, c->debut, c->fin)) {
            return 0;
        }
    }
    return 1;
}

/* 0 = ajoute, -1 = plus de memoire, -2 = conflit */
static int ajouterCreneau(Porte *porte, Date date, int debut, int fin,
                          const char *numeroVol) {
    if (!porte_estLibre(porte, date, debut, fin)) return -2;

    Creneau *nouveau = malloc(sizeof(Creneau));
    if (nouveau == NULL) return -1;
    nouveau->date = date;
    nouveau->debut = debut;
    nouveau->fin = fin;
    strcpy(nouveau->numeroVol, numeroVol);

    /* On avance jusqu'a la bonne place : tri par date, puis par debut */
    Creneau *precedent = NULL;
    Creneau *courant = porte->creneaux;
    while (courant != NULL
           && (dateEnNombre(courant->date) < dateEnNombre(date)
               || (dateEnNombre(courant->date) == dateEnNombre(date)
                   && courant->debut < debut))) {
        precedent = courant;
        courant = courant->suivant;
    }
    nouveau->suivant = courant;
    if (precedent == NULL) porte->creneaux = nouveau;
    else precedent->suivant = nouveau;

    porte->nbUtilisations++;
    return 0;
}

/* 0 = affecte, -1 = vol ou porte invalide, -2 = conflit */
int porte_affecterManuelle(Vol *vol, int idPorte) {
    Porte *porte = porte_rechercher(idPorte);
    if (vol == NULL || porte == NULL) return -1;
    if (vol->statut == ANNULE || vol->idPorte != -1) return -1;

    int resultat = ajouterCreneau(porte, vol->date, debutOccupation(vol),
                                  vol->depart, vol->numero);
    if (resultat == 0) vol->idPorte = idPorte;
    return resultat;
}

/* 0 = affecte, -1 = vol invalide, -3 = aucune porte libre */
int porte_affecterAuto(Vol *vol) {
    if (vol == NULL || vol->statut == ANNULE || vol->idPorte != -1) return -1;
    for (int id = 1; id <= nombrePortes; id++) {
        if (porte_affecterManuelle(vol, id) == 0) return 0;
    }
    return -3;
}

/* 0 = porte liberee, -1 = le vol n'avait pas de porte */
int porte_liberer(Vol *vol) {
    if (vol == NULL) return -1;
    Porte *porte = porte_rechercher(vol->idPorte);
    vol->idPorte = -1;
    if (porte == NULL) return -1;

    Creneau *precedent = NULL;
    Creneau *courant = porte->creneaux;
    while (courant != NULL && strcmp(courant->numeroVol, vol->numero) != 0) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) return -1;

    if (precedent == NULL) porte->creneaux = courant->suivant;
    else precedent->suivant = courant->suivant;
    free(courant);
    porte->nbUtilisations--;
    return 0;
}

void porte_afficherPlanning(Date date) {
    printf("\nPlanning des portes le %02d/%02d/%04d (1 case = 30 min)\n",
           date.jour, date.mois, date.annee);
    printf("          0h    3h    6h    9h    12h   15h   18h   21h\n");

    for (int i = 0; i < nombrePortes; i++) {
        printf("Porte %-3d|", portes[i].id);
        for (int t = 0; t < 1440; t += 30) {
            printf("%c", porte_estLibre(&portes[i], date, t, t + 30) ? '.' : '#');
        }
        printf("|");
        for (Creneau *c = portes[i].creneaux; c != NULL; c = c->suivant) {
            if (dateEnNombre(c->date) == dateEnNombre(date)) {
                printf(" %s(%02d:%02d-%02d:%02d)", c->numeroVol,
                       c->debut / 60, c->debut % 60, c->fin / 60, c->fin % 60);
            }
        }
        printf("\n");
    }
}

/* 1re ligne : nombre de portes. Ensuite : une ligne par creneau */
int porte_sauvegarder(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "w");
    if (f == NULL) {
        printf("[Erreur] Impossible d'ecrire dans %s !\n", cheminFichier);
        return -1;
    }
    fprintf(f, "%d\n", nombrePortes);
    for (int i = 0; i < nombrePortes; i++) {
        for (Creneau *c = portes[i].creneaux; c != NULL; c = c->suivant) {
            fprintf(f, "%d;%s;%d;%d;%d;%d;%d\n", portes[i].id, c->numeroVol,
                    c->date.jour, c->date.mois, c->date.annee, c->debut, c->fin);
        }
    }
    fclose(f);
    return 0;
}

int porte_charger(const char *cheminFichier) {
    FILE *f = fopen(cheminFichier, "r");
    if (f == NULL) return 0;   /* premier lancement : pas encore de fichier */

    char ligne[256];
    int nb;
    if (fgets(ligne, sizeof(ligne), f) == NULL || sscanf(ligne, "%d", &nb) != 1
        || porte_initialiser(nb) != 0) {
        printf("[Erreur] Fichier %s illisible !\n", cheminFichier);
        fclose(f);
        return -1;
    }

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        int id, debut, fin;
        char numeroVol[MAX_NUM_VOL];
        Date date;
        int lus = sscanf(ligne, "%d;%7[^;];%d;%d;%d;%d;%d", &id, numeroVol,
                         &date.jour, &date.mois, &date.annee, &debut, &fin);
        Porte *porte = (lus == 7) ? porte_rechercher(id) : NULL;
        if (porte == NULL || ajouterCreneau(porte, date, debut, fin, numeroVol) != 0) {
            printf("[Erreur] Ligne ignoree dans %s\n", cheminFichier);
        }
    }
    fclose(f);
    return 0;
}