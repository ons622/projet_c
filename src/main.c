#include <stdio.h>
#include "../include/passager.h"

int main(void) {
    Passager *liste = NULL;

    printf("=== Test Creation Passagers ===\n");
    Passager *p1 = passager_creer("B112233", "Ben Salah", "Ali", "TU712", 450000);
    Passager *p2 = passager_creer("C445566", "Trabelsi", "Sarra", "TU712", 520000);

    passager_ajouter(&liste, p1);
    passager_ajouter(&liste, p2);

    passager_afficherParVol(liste, "TU712");

    passager_sauvegarder(liste, "passagers_test.txt");
    printf("\n[OK] Sauvegarde effectuee dans passagers_test.txt\n");

    passager_liberer(&liste);
    printf("[OK] Memoire liberee avec succes.\n");

    return 0;
}