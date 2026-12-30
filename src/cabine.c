#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/cabine.h"
///////////////////////////////////////////////////////////////////////////////////////////////
Cabine* cabine_creer(const char *numeroVol, TypeAvion type) {
    Cabine *c = (Cabine*)malloc(sizeof(Cabine));
    if (c == NULL) {
        return NULL;
    }

    strncpy(c->numeroVol, numeroVol, MAX_NUM_VOL - 1);
    c->numeroVol[MAX_NUM_VOL - 1] = '\0';

    int nbBusiness = 0;

    switch (type) {
        case AVION_PETIT:
            c->nbRangees = 12; c->nbColonnes = 4; nbBusiness = 2;
            break;
        case AVION_MOYEN:
            c->nbRangees = 25; c->nbColonnes = 6; nbBusiness = 3;
            break;
        case AVION_GRAND:
            c->nbRangees = 40; c->nbColonnes = 9; nbBusiness = 5;
            break;
    }

    c->sieges = (Siege**)malloc(c->nbRangees * sizeof(Siege*));
    if (c->sieges == NULL) {
        free(c);
        return NULL;
    }

    for (int i = 0; i < c->nbRangees; i++) {
        c->sieges[i] = (Siege*)malloc(c->nbColonnes * sizeof(Siege));
        

        if (c->sieges[i] == NULL) {
            for (int k = 0; k < i; k++) free(c->sieges[k]);
            free(c->sieges);
            free(c);
            return NULL;
        }

        for (int j = 0; j < c->nbColonnes; j++) {
            c->sieges[i][j].occupe = 0;  
            c->sieges[i][j].idPassager = -1;
            c->sieges[i][j].classe = (i < nbBusiness) ? BUSINESS : ECONOMIE;
        }
    }

    return c;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void cabine_afficher(const Cabine *c) {
    if (c == NULL) return;

    printf("\n================ PLAN DE CABINE — VOL %s ================\n", c->numeroVol);
    printf("     ");

    for (int j = 0; j < c->nbColonnes; j++) {
        if (j == c->nbColonnes / 2) printf("   ");
        printf(" %c  ", 'A' + j);
    }
    printf("\n");

    int dejaSepareEco = 0;
    for (int i = 0; i < c->nbRangees; i++) {

        if (i > 0 && c->sieges[i][0].classe == ECONOMIE && !dejaSepareEco) {
            printf("     --- CLASSE ECONOMIQUE ---\n");
            dejaSepareEco = 1;
        }
        if (i == 0 && c->sieges[0][0].classe == BUSINESS) {
            printf("     --- CLASSE BUSINESS ---\n");
        }

        printf("%2d : ", i + 1);
        
        for (int j = 0; j < c->nbColonnes; j++) {
            if (j == c->nbColonnes / 2) printf(" | ");
            
            if (c->sieges[i][j].occupe) {
                printf("[X] "); 
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("Legende: [ ] = Libre | [X] = Occupe\n");
    printf("Taux de remplissage : %.2f %%\n\n", cabine_tauxRemplissage(c));
}
///////////////////////////////////////////////////////////////////////////////////////////////
static int decoderSiege(const char *codeSiege, const Cabine *c, int *rangee, int *colonne) {
    int len = strlen(codeSiege);
    if (len < 2 || len > 3) return -1;
    
    char lettreCol = toupper(codeSiege[len - 1]);
    if (!isalpha(lettreCol)) return -1;
    *colonne = lettreCol - 'A';

    int numRangee = atoi(codeSiege);
    *rangee = numRangee - 1;     

    if (*rangee < 0 || *rangee >= c->nbRangees || *colonne < 0 || *colonne >= c->nbColonnes) {
        return -1;
    }
    return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
int cabine_reserver(Cabine *c, const char *codeSiege, int idPassager) {
    if (c == NULL || codeSiege == NULL) return -1;

    int r, col;
    if (decoderSiege(codeSiege, c, &r, &col) != 0) {
        printf("[Erreur] Siege '%s' invalide ou inexistant !\n", codeSiege);
        return -1;
    }

    if (c->sieges[r][col].occupe == 1) {
        printf("[Erreur] Le siege '%s' est deja occupe !\n", codeSiege);
        return -2;
    }

    c->sieges[r][col].occupe = 1;
    c->sieges[r][col].idPassager = idPassager;
    return 0; 
}
///////////////////////////////////////////////////////////////////////////////////////////////
int cabine_annuler(Cabine *c, const char *codeSiege) {
    if (c == NULL || codeSiege == NULL) return -1;

    int r, col;
    if (decoderSiege(codeSiege, c, &r, &col) != 0) {
        printf("[Erreur] Siege '%s' invalide !\n", codeSiege);
        return -1;
    }

    if (c->sieges[r][col].occupe == 0) {
        printf("[Info] Le siege '%s' est deja libre.\n", codeSiege);
        return -2;
    }

    c->sieges[r][col].occupe = 0;
    c->sieges[r][col].idPassager = -1;
    return 0; 
}
///////////////////////////////////////////////////////////////////////////////////////////////
float cabine_tauxRemplissage(const Cabine *c) {
    if (c == NULL) return 0.0f;

    int total = c->nbRangees * c->nbColonnes;
    int occupes = 0;

    for (int i = 0; i < c->nbRangees; i++) {
        for (int j = 0; j < c->nbColonnes; j++) {
            if (c->sieges[i][j].occupe == 1) {
                occupes++;
            }
        }
    }
    return ((float)occupes / total) * 100.0f;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void cabine_liberer(Cabine *c) {
    if (c == NULL) return;
    for (int i = 0; i < c->nbRangees; i++) {
        free(c->sieges[i]);
    }
    free(c->sieges);
    free(c);
}
