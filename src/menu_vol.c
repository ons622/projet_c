#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/menu_vol.h"
#include "../include/vol.h"
#include "../include/porte.h"
#include "../include/historique.h"

#define FICHIER_VOLS "data/vols.txt"
#define FICHIER_PORTES "data/portes.txt"
#define FICHIER_HISTORIQUE "data/historique.csv"
#define NB_PORTES 5

/* Capacite de la soute en grammes : petit, moyen, grand avion */
static const long capacitesSoute[] = {1000000, 2000000, 5000000};

/* ---------- Saisie controlee ----------
   Chaque fonction repose la question tant que la reponse est fausse.
   Elle renvoie 1 si la saisie est bonne, 0 si on tape juste Entree. */

static int lireLigne(const char *question, char *texte, int taille) {
    printf("%s", question);
    fflush(stdout);
    if (fgets(texte, taille, stdin) == NULL) return 0;

    if (strchr(texte, '\n') == NULL) {
        int c;                    /* ligne trop longue : on jette la suite */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    texte[strcspn(texte, "\r\n")] = '\0';
    return texte[0] != '\0';
}

static int lireEntier(const char *question, int min, int max, int *resultat) {
    char texte[50];
    while (lireLigne(question, texte, sizeof(texte))) {
        char *fin;
        long valeur = strtol(texte, &fin, 10);
        if (fin != texte && *fin == '\0' && valeur >= min && valeur <= max) {
            *resultat = (int)valeur;
            return 1;
        }
        printf("[Erreur] Tapez un nombre entre %d et %d.\n", min, max);
    }
    return 0;
}

/* Lit un code en majuscules, par exemple TU712 ou CDG */
static int lireCode(const char *question, char *code, int min, int max) {
    char texte[50];
    while (lireLigne(question, texte, sizeof(texte))) {
        int longueur = (int)strlen(texte);
        int valide = longueur >= min && longueur <= max;
        for (int i = 0; i < longueur; i++) {
            if (!isalnum((unsigned char)texte[i])) valide = 0;
            texte[i] = (char)toupper((unsigned char)texte[i]);
        }
        if (valide) {
            strcpy(code, texte);
            return 1;
        }
        if (min == max) printf("[Erreur] Il faut exactement %d lettres.\n", min);
        else printf("[Erreur] Il faut %d a %d lettres ou chiffres.\n", min, max);
    }
    return 0;
}

/* Lit une heure comme 10:30 et la transforme en minutes (630) */
static int lireHeure(const char *question, int *minutes) {
    char texte[50];
    while (lireLigne(question, texte, sizeof(texte))) {
        int h, m;
        char reste;
        if (sscanf(texte, "%2d:%2d%c", &h, &m, &reste) == 2
            && h >= 0 && h <= 23 && m >= 0 && m <= 59) {
            *minutes = h * 60 + m;
            return 1;
        }
        printf("[Erreur] Heure invalide. Exemple : 10:30\n");
    }
    return 0;
}

static int dateValide(Date d) {
    int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((d.annee % 4 == 0 && d.annee % 100 != 0) || d.annee % 400 == 0) jours[1] = 29;
    if (d.annee < 2000 || d.mois < 1 || d.mois > 12) return 0;
    return d.jour >= 1 && d.jour <= jours[d.mois - 1];
}

static int lireDate(const char *question, Date *date) {
    char texte[50];
    while (lireLigne(question, texte, sizeof(texte))) {
        char reste;
        if (sscanf(texte, "%2d/%2d/%4d%c", &date->jour, &date->mois,
                   &date->annee, &reste) == 3 && dateValide(*date)) {
            return 1;
        }
        printf("[Erreur] Date invalide. Exemple : 15/01/2027\n");
    }
    return 0;
}

/* Demande un numero et renvoie le vol, ou NULL s'il n'existe pas */
static Vol* demanderVol(void) {
    char numero[MAX_NUM_VOL];
    if (!lireCode("Numero du vol : ", numero, 3, MAX_NUM_VOL - 1)) return NULL;
    Vol *v = vol_rechercher(numero);
    if (v == NULL) printf("[Erreur] Le vol %s n'existe pas.\n", numero);
    return v;
}

/* 1 si on peut encore changer ce vol, 0 sinon */
static int estModifiable(const Vol *v) {
    if (v->statut == PREVU || v->statut == EMBARQUEMENT) return 1;
    printf("[Erreur] Le vol %s est annule ou deja parti.\n", v->numero);
    return 0;
}

/* ---------- Les choix du menu ---------- */

static void choixAjouter(void) {
    char numero[MAX_NUM_VOL], origine[4], destination[4];
    Date date;
    int depart, arrivee, type, prix;

    if (!lireCode("Numero (ex. TU712) : ", numero, 3, MAX_NUM_VOL - 1)) return;
    if (vol_rechercher(numero) != NULL) {
        printf("[Erreur] Le vol %s existe deja.\n", numero);
        return;
    }
    if (!lireCode("Origine (ex. TUN) : ", origine, 3, 3)) return;
    if (!lireCode("Destination (ex. CDG) : ", destination, 3, 3)) return;
    if (strcmp(origine, destination) == 0) {
        printf("[Erreur] L'origine et la destination sont identiques.\n");
        return;
    }
    if (!lireDate("Date (ex. 15/01/2027) : ", &date)) return;
    if (!lireHeure("Depart (ex. 10:30) : ", &depart)) return;
    if (!lireHeure("Arrivee (ex. 13:00) : ", &arrivee)) return;
    if (!lireEntier("Avion (1 = petit, 2 = moyen, 3 = grand) : ", 1, 3, &type)) return;
    if (!lireEntier("Prix en dinars (ex. 450) : ", 1, 10000, &prix)) return;

    Vol *v = vol_creer(numero, origine, destination, date, depart, arrivee,
                       (TypeAvion)(type - 1), prix * 1000L, capacitesSoute[type - 1]);
    if (vol_ajouter(v) == 0) printf("[OK] Vol %s ajoute.\n", numero);
}

static void choixModifier(void) {
    int depart, arrivee, prix;
    Vol *v = demanderVol();
    if (v == NULL || !estModifiable(v)) return;

    int anciennePorte = v->idPorte;
    if (!lireHeure("Nouveau depart (ex. 10:30) : ", &depart)) return;
    if (!lireHeure("Nouvelle arrivee (ex. 13:00) : ", &arrivee)) return;
    if (!lireEntier("Nouveau prix en dinars : ", 1, 10000, &prix)) return;

    if (vol_modifier(v->numero, depart, arrivee, prix * 1000L) != 0) {
        printf("[Erreur] L'arrivee doit etre apres le depart, le meme jour.\n");
        return;
    }
    printf("[OK] Vol %s modifie.\n", v->numero);
    if (anciennePorte != -1 && v->idPorte == -1) {
        printf("L'heure a change : la porte %d est liberee. Choix 5 pour une autre.\n",
               anciennePorte);
    }
}

static void choixAnnuler(void) {
    Vol *v = demanderVol();
    if (v == NULL || !estModifiable(v)) return;
    if (vol_annuler(v->numero) == 0) {
        printf("[OK] Vol %s annule, sa porte est libre.\n", v->numero);
    }
}

static void choixPorte(void) {
    int id;
    Vol *v = demanderVol();
    if (v == NULL || !estModifiable(v)) return;
    if (!lireEntier("Porte (0 = choix automatique) : ", 0, 99, &id)) return;
    if (id != 0 && porte_rechercher(id) == NULL) {
        printf("[Erreur] La porte %d n'existe pas.\n", id);
        return;
    }

    /* Si le vol a deja une porte, on la rend avant d'en chercher une autre */
    int anciennePorte = v->idPorte;
    if (anciennePorte != -1) porte_liberer(v);

    int resultat = (id == 0) ? porte_affecterAuto(v) : porte_affecterManuelle(v, id);
    if (resultat == 0) {
        printf("[OK] Vol %s : porte %d.\n", v->numero, v->idPorte);
        return;
    }
    if (resultat == -2) printf("[Refuse] La porte %d est deja prise a cette heure.\n", id);
    else if (resultat == -3) printf("[Refuse] Aucune porte libre a cette heure.\n");
    else printf("[Erreur] Affectation impossible.\n");

    if (anciennePorte != -1) {
        porte_affecterManuelle(v, anciennePorte);
        printf("Le vol %s garde la porte %d.\n", v->numero, anciennePorte);
    }
}

static void choixPlanning(void) {
    Date date;
    if (lireDate("Date (ex. 15/01/2027) : ", &date)) porte_afficherPlanning(date);
}

static void choixHistorique(void) {
    char numero[MAX_NUM_VOL];
    if (lireCode("Numero du vol : ", numero, 3, MAX_NUM_VOL - 1)) {
        historique_afficherVol(numero);
    }
}

/* ---------- Fonctions appelees par le programme principal ---------- */

void menuVol_charger(void) {
    porte_initialiser(NB_PORTES);   /* utile si le fichier n'existe pas encore */
    vol_charger(FICHIER_VOLS);
    porte_charger(FICHIER_PORTES);
    historique_charger(FICHIER_HISTORIQUE);
}

void menuVol_lancer(void) {
    int choix = -1;
    while (choix != 0) {
        printf("\n===== VOLS ET PORTES =====\n");
        printf("1. Afficher les vols\n");
        printf("2. Ajouter un vol\n");
        printf("3. Modifier un vol\n");
        printf("4. Annuler un vol\n");
        printf("5. Affecter une porte\n");
        printf("6. Planning des portes\n");
        printf("7. Historique d'un vol\n");
        printf("0. Quitter ce menu\n");
        printf("(Entree seule pendant une saisie = retour au menu)\n");

        if (!lireEntier("Votre choix : ", 0, 7, &choix)) {
            if (feof(stdin)) return;   /* plus rien a lire : on sort */
            choix = -1;
            continue;
        }
        switch (choix) {
            case 1: vol_afficherTous(); break;
            case 2: choixAjouter(); break;
            case 3: choixModifier(); break;
            case 4: choixAnnuler(); break;
            case 5: choixPorte(); break;
            case 6: choixPlanning(); break;
            case 7: choixHistorique(); break;
        }
    }
}

int menuVol_sauvegarder(void) {
    int vols = vol_sauvegarder(FICHIER_VOLS);
    int portes = porte_sauvegarder(FICHIER_PORTES);
    return (vols == 0 && portes == 0) ? 0 : -1;
}

void menuVol_liberer(void) {
    historique_liberer();
    porte_libererTout();
    vol_liberer();
}