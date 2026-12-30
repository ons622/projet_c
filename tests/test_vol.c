#include <stdio.h>
#include <string.h>
#include "../include/vol.h"

static int echecs = 0;

static void verifier(const char *nom, int condition) {
    printf("[%s] %s\n", condition ? "OK" : "ECHEC", nom);
    if (!condition) echecs++;
}

int main(void) {
    const char *fichier = "test_vols.txt";
    Date d = {15, 1, 2027};

    /* 630 = 10h30, 480 = 8h00 */
    verifier("ajouter TU712", vol_ajouter(vol_creer("TU712", "TUN", "CDG", d, 630, 780, AVION_MOYEN, 450000, 2000000)) == 0);
    verifier("ajouter TU880", vol_ajouter(vol_creer("TU880", "TUN", "FCO", d, 480, 560, AVION_PETIT, 300000, 1000000)) == 0);
    verifier("refuser TU712 en double", vol_ajouter(vol_creer("TU712", "TUN", "CDG", d, 630, 780, AVION_MOYEN, 450000, 2000000)) == -2);
    verifier("refuser un vol qui passe minuit", vol_ajouter(vol_creer("TU999", "TUN", "CDG", d, 1410, 70, AVION_MOYEN, 450000, 2000000)) == -1);
    verifier("la liste est triee par heure", strcmp(vol_premier()->numero, "TU880") == 0);
    vol_afficherTous();

    verifier("modifier TU712 (depart 7h00)", vol_modifier("TU712", 420, 570, 500000) == 0);
    verifier("TU712 passe en premier", strcmp(vol_premier()->numero, "TU712") == 0);
    verifier("annuler TU880", vol_annuler("TU880") == 0);
    verifier("annuler un vol inconnu", vol_annuler("XX000") == -1);

    verifier("sauvegarder", vol_sauvegarder(fichier) == 0);
    vol_liberer();
    verifier("liste vide apres liberer", vol_premier() == NULL);
    vol_charger(fichier);
    verifier("TU712 retrouve", vol_rechercher("TU712") != NULL);
    verifier("TU880 toujours annule", vol_rechercher("TU880") != NULL && vol_rechercher("TU880")->statut == ANNULE);
    vol_afficherTous();

    vol_liberer();
    remove(fichier);
    printf("\n%d echec(s)\n", echecs);
    return echecs;
}