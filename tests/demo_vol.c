#include <stdio.h>
#include "../include/menu_vol.h"

/* Lance seulement la partie vols, portes et historique */
int main(void) {
    menuVol_charger();
    menuVol_lancer();
    if (menuVol_sauvegarder() == 0) printf("[OK] Vols et portes sauvegardes.\n");
    menuVol_liberer();
    return 0;
}