#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/auth.h"

int main(void) {
    srand(time(NULL)); // Initialiser l'aléatoire pour le sel !

    printf("=== Test Module Auth ===\n");
    // Creation d'un admin et d'un agent
    auth_creerUtilisateur("admin", "SkyOps2026!", ROLE_ADMIN);
    auth_creerUtilisateur("ons", "123456", ROLE_AGENT);

    // Sauvegarde binaire
    auth_sauvegarder("data/users.dat");
    printf("[OK] Utilisateurs sauvegardes dans data/users.dat\n\n");

    // Test mauvaise connexion
    printf("--- Test mot de passe faux ---\n");
    auth_connexion("ons", "wrongpass");

    // Test bonne connexion
    printf("\n--- Test mot de passe correct ---\n");
    if (auth_connexion("ons", "123456") == 0) {
        Utilisateur *u = auth_utilisateurCourant();
        printf("[SUCCES] Bienvenue %s ! (Role ID: %d, Hash: %lu)\n", u->login, u->role, u->hash);
    }

    return 0;
}