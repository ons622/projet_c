#include <stdio.h>
#include "../include/cabine.h"

int main(void) {
    // Creation d'une cabine avion moyen (25x6) -> ou petit (12x4) pour tester
    Cabine *c = cabine_creer("TU712", AVION_PETIT);

    // Reservation des sieges
    cabine_reserver(c, "1A", 1);  // Business
    cabine_reserver(c, "1B", 2);  // Business
    cabine_reserver(c, "5C", 3);  // Economie
    
    // Test erreurs (doivent etre refuses)
    cabine_reserver(c, "5C", 4);  // deja occupe!
    cabine_reserver(c, "99Z", 5); // inexistant!

    // Affichage ASCII
    cabine_afficher(c);

    // Liberation memoire
    cabine_liberer(c);
    printf("[OK] Cabine liberee proprement.\n");

    return 0;
}