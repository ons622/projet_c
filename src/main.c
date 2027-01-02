#include <stdio.h>
<<<<<<< Updated upstream
#include "../include/prix.h"

int main(void) {
    printf("=== Test Module Prix Dynamique ===\n");

    /* Test 1 : Vol presque vide, reserve longtemps a l'avance */
    prix_afficherDetail(400000, 30, 45);

    /* Test 2 : Cas du cahier des charges (85%, 5 jours avant) */
    prix_afficherDetail(100000, 85, 5);

    /* Test 3 : Remplissage moyen (60%, 15 jours avant) */
    prix_afficherDetail(300000, 60, 15);
=======
#include <stdlib.h>
#include <string.h>
#include "../include/auth.h"
#include "../include/passager.h"
#include "../include/tour.h"
#include "../include/logger.h"
#include "../include/common.h"

void afficherMenuAdmin(Tour *tour, Passager **liste) {
    int choix;
    do {
        printf("\n--- MENU ADMIN ---\n");
        printf("1. Afficher etat de la tour\n");
        printf("2. Afficher passagers\n");
        printf("3. Quitter le menu admin\n");
        printf("Choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            tour_afficher(tour);
        } else if (choix == 2) {
            passager_afficherParVol(*liste, "TU712");
        }
    } while (choix != 3);
}

void afficherMenuControleur(Tour *tour) {
    int choix;
    do {
        printf("\n--- MENU CONTROLEUR (PISTES) ---\n");
        printf("1. Afficher pistes\n");
        printf("2. Ajouter atterrissage (Urgence)\n");
        printf("3. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            tour_afficher(tour);
        } else if (choix == 2) {
            tour_demanderAtterrissage(tour, "EX123", PRIO_URGENCE, 700);
            printf("[OK] Vol d'urgence EX123 ajoute.\n");
            log_action("controleur", "Ajout atterrissage urgence EX123");
        }
    } while (choix != 3);
}

void afficherMenuAgent(Passager **liste) {
    int choix;
    do {
        printf("\n--- MENU AGENT (PASSAGERS) ---\n");
        printf("1. Afficher passagers du vol TU712\n");
        printf("2. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            passager_afficherParVol(*liste, "TU712");
        }
    } while (choix != 2);
}

int main(void) {
    // 1. Chargement initial (Simulation auth + data)
    auth_charger("data/users.dat");
    
    // Si aucun utilisateur n'existe, on cree un admin par defaut (pour le test)
    // (Normalement fait au premier lancement)
    
    printf("========================================\n");
    printf("       SKYOPs - AEROPORT SYSTEM         \n");
    printf("========================================\n");

    char login[30], mdp[30];
    printf("Login : ");
    scanf("%s", login);
    printf("Mot de passe : ");
    scanf("%s", mdp); // (Note: fgets est preferable, mais on garde simple pour l'instant)

    if (auth_connexion(login, mdp) == 0) {
        Utilisateur *u = auth_utilisateurCourant();
        printf("[SUCCES] Connexion etablie en tant que %s\n", u->login);
        log_action(u->login, "Connexion au systeme");

        // Initialisation structures globales pour la demo
        Tour tour;
        tour_initialiser(&tour);
        Passager *liste = NULL;
        // Ajout passager test
        passager_ajouter(&liste, passager_creer("B112233", "Ben Salah", "Ali", "TU712", 450000));

        // Aiguillage selon le Rôle
        if (u->role == ROLE_ADMIN) {
            afficherMenuAdmin(&tour, &liste);
        } else if (u->role == ROLE_CONTROLEUR) {
            afficherMenuControleur(&tour);
        } else if (u->role == ROLE_AGENT) {
            afficherMenuAgent(&liste);
        }

        // Nettoyage sortie
        tour_liberer(&tour);
        passager_liberer(&liste);
    } else {
        printf("[ECHEC] Connexion refusee.\n");
        log_action(login, "Tentative de connexion echouee");
    }
>>>>>>> Stashed changes

    return 0;
}