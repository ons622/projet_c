#ifndef MENU_VOL_H
#define MENU_VOL_H

/* Charge vols, portes et historique : une seule fois, au demarrage */
void menuVol_charger(void);

/* Affiche le menu jusqu'a ce que l'utilisateur tape 0 */
void menuVol_lancer(void);

/* Sauvegarde les vols et les portes. 0 = tout est ecrit, -1 = erreur */
int menuVol_sauvegarder(void);

/* Libere la memoire des trois modules : a la fin du programme */
void menuVol_liberer(void);

#endif