#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/historique.h"

static EntreeHistorique *entrees = NULL;   /* tableau dynamique */
static int nombre = 0;                     /* cases utilisees */
static int capacite = 0;                   /* cases reservees en memoire */

static const char *nomsJour[] = {
    "lundi", "mardi", "mercredi", "jeudi", "vendredi", "samedi", "dimanche"
};

/* Calcule le jour de la semaine : 0 = lundi ... 6 = dimanche */
static int jourDeLaSemaine(Date d) {
    struct tm t = {0};
    t.tm_mday = d.jour;
    t.tm_mon = d.mois - 1;        /* en C, janvier = 0 */
    t.tm_year = d.annee - 1900;   /* en C, on compte depuis 1900 */
    t.tm_hour = 12;
    mktime(&t);                   /* remplit t.tm_wday : 0 = dimanche */
    return (t.tm_wday + 6) % 7;
}

/* Ajoute une entree au tableau. 0 = ajoutee, -1 = plus de memoire */
static int ajouterEntree(EntreeHistorique e) {
    if (nombre == capacite) {
        int nouvelleCapacite = (capacite == 0) ? 16 : capacite * 2;
        EntreeHistorique *temp = realloc(entrees,
                                         nouvelleCapacite * sizeof(EntreeHistorique));
        if (temp == NULL) {
            printf("[Erreur] Echec d'allocation memoire pour l'historique !\n");
            return -1;
        }
        entrees = temp;
        capacite = nouvelleCapacite;
    }
    entrees[nombre] = e;
    nombre++;
    return 0;
}

/* 0 = enregistre, -1 = erreur (vol pas arrive, nombres faux, fichier) */
int historique_enregistrer(const Vol *vol, int nbReserves, int nbAbsents,
                           const char *cheminFichier) {
    if (vol == NULL || vol->statut != ARRIVE) return -1;
    if (nbAbsents < 0 || nbAbsents > nbReserves) return -1;

    EntreeHistorique e;
    strcpy(e.numeroVol, vol->numero);
    e.jourSemaine = jourDeLaSemaine(vol->date);
    e.heurePrevue = vol->depart;
    e.retardMinutes = vol->retardMinutes;
    e.nbReserves = nbReserves;
    e.nbAbsents = nbAbsents;

    FILE *f = fopen(cheminFichier, "a");   /* "a" = ajouter a la fin */
    if (f == NULL) {
        printf("[Erreur] Impossible d'ecrire dans %s !\n", cheminFichier);
        return -1;
    }
    if (ajouterEntree(e) != 0) {
        fclose(f);
        return -1;
    }
    /* Le \n est au debut : la ligne ne se colle jamais a la precedente */
    fprintf(f, "\n%s;%d;%d;%d;%d;%d", e.numeroVol, e.jourSemaine, e.heurePrevue,
            e.retardMinutes, e.nbReserves, e.nbAbsents);
    fclose(f);
    return 0;
}

int historique_charger(const char *cheminFichier) {
    historique_liberer();
    FILE *f = fopen(cheminFichier, "r");
    if (f == NULL) return 0;   /* premier lancement : pas encore de fichier */

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        /* On saute les lignes vides et les commentaires (#) */
        if (ligne[0] == '#' || ligne[0] == '\n' || ligne[0] == '\r') continue;

        EntreeHistorique e;
        int lus = sscanf(ligne, "%7[^;];%d;%d;%d;%d;%d", e.numeroVol,
                         &e.jourSemaine, &e.heurePrevue, &e.retardMinutes,
                         &e.nbReserves, &e.nbAbsents);
        if (lus != 6 || e.jourSemaine < 0 || e.jourSemaine > 6
            || e.nbAbsents < 0 || e.nbAbsents > e.nbReserves) {
            printf("[Erreur] Ligne ignoree dans %s\n", cheminFichier);
            continue;
        }
        if (ajouterEntree(e) != 0) {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int historique_nombre(void) {
    return nombre;
}

const EntreeHistorique* historique_obtenir(int indice) {
    if (indice < 0 || indice >= nombre) return NULL;
    return &entrees[indice];
}

/* Taux d'absence en pourcent entier : 6 veut dire 6 % */
int historique_tauxAbsence(const char *numeroVol) {
    long reserves = 0, absents = 0;
    for (int i = 0; i < nombre; i++) {
        if (strcmp(entrees[i].numeroVol, numeroVol) == 0) {
            reserves += entrees[i].nbReserves;
            absents += entrees[i].nbAbsents;
        }
    }
    if (reserves == 0) return -1;   /* evite la division par zero */
    return (int)(absents * 100 / reserves);
}

/* Retard moyen en minutes */
int historique_retardMoyen(const char *numeroVol) {
    long total = 0;
    int nb = 0;
    for (int i = 0; i < nombre; i++) {
        if (strcmp(entrees[i].numeroVol, numeroVol) == 0) {
            total += entrees[i].retardMinutes;
            nb++;
        }
    }
    if (nb == 0) return -1;
    return (int)(total / nb);
}

void historique_afficherVol(const char *numeroVol) {
    printf("\nHistorique du vol %s\n", numeroVol);
    printf("%-9s | %-6s | %-8s | %-8s | %-7s\n",
           "Jour", "Heure", "Retard", "Reserves", "Absents");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < nombre; i++) {
        if (strcmp(entrees[i].numeroVol, numeroVol) == 0) {
            printf("%-9s | %02d:%02d  | %4d min | %8d | %7d\n",
                   nomsJour[entrees[i].jourSemaine],
                   entrees[i].heurePrevue / 60, entrees[i].heurePrevue % 60,
                   entrees[i].retardMinutes, entrees[i].nbReserves,
                   entrees[i].nbAbsents);
        }
    }
    if (historique_retardMoyen(numeroVol) == -1) {
        printf("Aucun historique pour ce vol.\n");
    } else {
        printf("Retard moyen : %d min, taux d'absence : %d %%\n",
               historique_retardMoyen(numeroVol), historique_tauxAbsence(numeroVol));
    }
}

void historique_liberer(void) {
    free(entrees);
    entrees = NULL;
    nombre = 0;
    capacite = 0;
}