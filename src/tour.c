#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/tour.h"

// Initialiser la tour de contrôle
void tour_initialiser(Tour *tour) {
    if (tour == NULL) return;
    tour->atterrissages = NULL;
    tour->teteDecollage = NULL;
    tour->queueDecollage = NULL;
    tour->nbDecollagesEnAttente = 0;
}

// Demander un atterrissage (File de priorité triée)
int tour_demanderAtterrissage(Tour *tour, const char *numeroVol, Priorite prio, int heure) {
    if (tour == NULL || numeroVol == NULL) return -1;

    DemandePiste *nouvelle = (DemandePiste *)malloc(sizeof(DemandePiste));
    if (nouvelle == NULL) return -1;

    strncpy(nouvelle->numeroVol, numeroVol, MAX_NUM_VOL - 1);
    nouvelle->numeroVol[MAX_NUM_VOL - 1] = '\0';
    nouvelle->priorite = prio;
    nouvelle->heureDemande = heure;
    nouvelle->suivant = NULL;

    // Cas 1: Liste vide ou insertion en tête (si priorité plus haute, ou même priorité mais heure plus tôt)
    if (tour->atterrissages == NULL || 
        tour->atterrissages->priorite > prio || 
        (tour->atterrissages->priorite == prio && tour->atterrissages->heureDemande > heure)) {
        nouvelle->suivant = tour->atterrissages;
        tour->atterrissages = nouvelle;
        return 0;
    }

    // Cas 2: Recherche de la bonne position (Insertion triée)
    DemandePiste *actuel = tour->atterrissages;
    while (actuel->suivant != NULL && 
           (actuel->suivant->priorite < prio || 
            (actuel->suivant->priorite == prio && actuel->suivant->heureDemande <= heure))) {
        actuel = actuel->suivant;
    }

    nouvelle->suivant = actuel->suivant;
    actuel->suivant = nouvelle;

    return 0;
}

// Demander un décollage (File FIFO en queue)
int tour_demanderDecollage(Tour *tour, const char *numeroVol) {
    if (tour == NULL || numeroVol == NULL) return -1;

    DemandePiste *nouvelle = (DemandePiste *)malloc(sizeof(DemandePiste));
    if (nouvelle == NULL) return -1;

    strncpy(nouvelle->numeroVol, numeroVol, MAX_NUM_VOL - 1);
    nouvelle->numeroVol[MAX_NUM_VOL - 1] = '\0';
    nouvelle->priorite = PRIO_NORMALE; // Décollage par défaut
    nouvelle->heureDemande = 0;
    nouvelle->suivant = NULL;

    if (tour->queueDecollage == NULL) {
        tour->teteDecollage = nouvelle;
        tour->queueDecollage = nouvelle;
    } else {
        tour->queueDecollage->suivant = nouvelle;
        tour->queueDecollage = nouvelle;
    }

    tour->nbDecollagesEnAttente++;
    return 0;
}

// Afficher l'état des pistes
void tour_afficher(Tour *tour) {
    if (tour == NULL) return;

    printf("\n=== TOUR DE CONTRÔLE : ETAT DES PISTES ===\n");
    
    printf("--- Atterrissages en attente (Priorite) ---\n");
    DemandePiste *att = tour->atterrissages;
    if (att == NULL) {
        printf("Aucun avion en attente d'atterrissage.\n");
    } else {
        int i = 1;
        while (att != NULL) {
            printf("%d. Vol %s | Priorite : %d | Heure : %d min\n", i++, att->numeroVol, att->priorite, att->heureDemande);
            att = att->suivant;
        }
    }

    printf("--- Décollages en attente (FIFO) [Total: %d] ---\n", tour->nbDecollagesEnAttente);
    DemandePiste *dec = tour->teteDecollage;
    if (dec == NULL) {
        printf("Aucun avion en attente de décollage.\n");
    } else {
        int i = 1;
        while (dec != NULL) {
            printf("%d. Vol %s\n", i++, dec->numeroVol);
            dec = dec->suivant;
        }
    }
    printf("==========================================\n");
}

// Libérer la mémoire de la tour
void tour_liberer(Tour *tour) {
    if (tour == NULL) return;

    // Libérer atterrissages
    DemandePiste *actuel = tour->atterrissages;
    while (actuel != NULL) {
        DemandePiste *temp = actuel;
        actuel = actuel->suivant;
        free(temp);
    }
    tour->atterrissages = NULL;

    // Libérer décollages
    actuel = tour->teteDecollage;
    while (actuel != NULL) {
        DemandePiste *temp = actuel;
        actuel = actuel->suivant;
        free(temp);
    }
    tour->teteDecollage = NULL;
    tour->queueDecollage = NULL;
    tour->nbDecollagesEnAttente = 0;
}