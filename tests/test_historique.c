#include <stdio.h>
#include <string.h>
#include "../include/historique.h"

static int echecs = 0;

static void verifier(const char *nom, int condition) {
    printf("[%s] %s\n", condition ? "OK" : "ECHEC", nom);
    if (!condition) echecs++;
}

int main(void) {
    const char *fichier = "test_historique.csv";
    remove(fichier);

    Vol v = {0};
    strcpy(v.numero, "TU900");
    v.date.jour = 15;
    v.date.mois = 1;
    v.date.annee = 2027;          /* un vendredi */
    v.depart = 630;
    v.retardMinutes = 20;
    v.statut = PREVU;

    verifier("refuser un vol pas encore arrive", historique_enregistrer(&v, 100, 5, fichier) == -1);
    v.statut = ARRIVE;
    verifier("refuser plus d'absents que de reserves", historique_enregistrer(&v, 100, 101, fichier) == -1);
    verifier("enregistrer le 1er trajet", historique_enregistrer(&v, 100, 5, fichier) == 0);
    v.retardMinutes = 40;
    verifier("enregistrer le 2e trajet", historique_enregistrer(&v, 100, 7, fichier) == 0);

    historique_liberer();
    verifier("vide apres liberer", historique_nombre() == 0);
    verifier("charger 2 trajets", historique_charger(fichier) == 0 && historique_nombre() == 2);
    verifier("15/01/2027 est un vendredi", historique_obtenir(0) != NULL && historique_obtenir(0)->jourSemaine == 4);
    verifier("retard moyen = 30 min", historique_retardMoyen("TU900") == 30);
    verifier("taux d'absence = 6 %", historique_tauxAbsence("TU900") == 6);
    verifier("vol inconnu = -1", historique_tauxAbsence("XX000") == -1);

    historique_charger("data/historique.csv");
    verifier("fichier de demo : au moins 60 trajets", historique_nombre() >= 60);
    historique_afficherVol("TU712");

    historique_liberer();
    remove(fichier);
    printf("\n%d echec(s)\n", echecs);
    return echecs;
}