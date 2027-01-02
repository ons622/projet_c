#include <stdio.h>
#include "../include/prix.h"

static int getCoefRemplissage(int tauxRemplissage) {
    if (tauxRemplissage > 80) return 50;    
    if (tauxRemplissage >= 50) return 20;     
    return 0;                                 
}

static int getCoefUrgence(int joursAvantVol) {
    if (joursAvantVol <= 7) return 40;       
    if (joursAvantVol <= 30) return 15;    
    return 0;                                
}


long prix_calculer(long prixBase, int tauxRemplissage, int joursAvantVol) {
    if (prixBase < 0) return 0;

    int coefRemp = getCoefRemplissage(tauxRemplissage);
    int coefUrg  = getCoefUrgence(joursAvantVol);
    long prix = (prixBase * (100 + coefRemp)) / 100;
    prix = (prix * (100 + coefUrg)) / 100;

    return prix;
}

void prix_afficherDetail(long prixBase, int tauxRemplissage, int joursAvantVol) {
    int coefRemp = getCoefRemplissage(tauxRemplissage);
    int coefUrg  = getCoefUrgence(joursAvantVol);
    long prixFinal = prix_calculer(prixBase, tauxRemplissage, joursAvantVol);

    printf("\n--- Detail Prix Dynamique ---\n");
    printf("Prix de base        : %ld.%03ld DT\n", prixBase / 1000, prixBase % 1000);
    printf("Remplissage (%d%%)   : +%d%%\n", tauxRemplissage, coefRemp);
    printf("Urgence (%d jours)  : +%d%%\n", joursAvantVol, coefUrg);
    printf("==> PRIX FINAL      : %ld.%03ld DT\n", prixFinal / 1000, prixFinal % 1000);
}