#include <stdio.h>
#include "../include/prix.h"

int main(void) {
    printf("=== Test Module Prix Dynamique ===\n");

    /* Test 1 : Vol presque vide, reserve longtemps a l'avance */
    prix_afficherDetail(400000, 30, 45);

    /* Test 2 : Cas du cahier des charges (85%, 5 jours avant) */
    prix_afficherDetail(100000, 85, 5);

    /* Test 3 : Remplissage moyen (60%, 15 jours avant) */
    prix_afficherDetail(300000, 60, 15);

    return 0;
}