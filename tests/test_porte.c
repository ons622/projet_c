#include <stdio.h>
#include "../include/vol.h"
#include "../include/porte.h"

static int echecs = 0;

static void verifier(const char *nom, int condition) {
    printf("[%s] %s\n", condition ? "OK" : "ECHEC", nom);
    if (!condition) echecs++;
}

/* Cree un vol, l'ajoute a la liste et le renvoie */
static Vol* nouveauVol(const char *numero, Date d, int depart) {
    vol_ajouter(vol_creer(numero, "TUN", "CDG", d, depart, depart + 120,
                          AVION_MOYEN, 450000, 2000000));
    return vol_rechercher(numero);
}

int main(void) {
    const char *fichier = "test_portes.txt";
    Date d1 = {15, 1, 2027};
    Date d2 = {16, 1, 2027};

    Vol *a = nouveauVol("TU100", d1, 660);   /* porte prise 10h15-11h00 */
    Vol *b = nouveauVol("TU200", d1, 690);   /* porte prise 10h45-11h30 */
    Vol *c = nouveauVol("TU300", d1, 705);   /* porte prise 11h00-11h45 */
    Vol *d = nouveauVol("TU400", d1, 680);   /* porte prise 10h35-11h20 */
    Vol *e = nouveauVol("TU500", d2, 660);   /* meme heure, autre jour */

    verifier("creer 2 portes", porte_initialiser(2) == 0);
    verifier("TU100 va a la porte 1", porte_affecterAuto(a) == 0 && a->idPorte == 1);
    verifier("TU200 refuse a la porte 1 (conflit)", porte_affecterManuelle(b, 1) == -2);
    verifier("TU200 va a la porte 2", porte_affecterAuto(b) == 0 && b->idPorte == 2);
    verifier("TU300 suit TU100 a la porte 1", porte_affecterAuto(c) == 0 && c->idPorte == 1);
    verifier("TU400 : aucune porte libre", porte_affecterAuto(d) == -3 && d->idPorte == -1);
    verifier("TU500 : autre jour, porte 1", porte_affecterAuto(e) == 0 && e->idPorte == 1);
    verifier("porte 9 inconnue", porte_affecterManuelle(d, 9) == -1);
    porte_afficherPlanning(d1);

    verifier("annuler TU200 libere sa porte", vol_annuler("TU200") == 0 && b->idPorte == -1);
    verifier("TU400 prend la place", porte_affecterAuto(d) == 0 && d->idPorte == 2);
    verifier("changer l'heure de TU300 libere sa porte",
             vol_modifier("TU300", 900, 1020, 450000) == 0 && c->idPorte == -1);

    verifier("sauvegarder", porte_sauvegarder(fichier) == 0);
    porte_libererTout();
    verifier("charger", porte_charger(fichier) == 0);
    verifier("porte 1 retrouvee avec 2 creneaux",
             porte_rechercher(1) != NULL && porte_rechercher(1)->nbUtilisations == 2);
    porte_afficherPlanning(d1);

    porte_libererTout();
    vol_liberer();
    remove(fichier);
    printf("\n%d echec(s)\n", echecs);
    return echecs;
}