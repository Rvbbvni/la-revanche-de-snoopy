/**
 * @file menu.h
 * @brief Gestion de l'interface des menus, regles, mots de passe et ecrans de fin.
 */

#ifndef MENU_H
#define MENU_H

#include "types.h"

/**
 * @brief Affiche le menu principal et retourne le choix de l'utilisateur (1 a 6).
 * 
 * 1. Regles du jeu
 * 2. Lancer un nouveau Jeu a partir du niveau 1
 * 3. Charger une partie
 * 4. Lancer directement un niveau via son Mot de passe
 * 5. Scores
 * 6. Quitter
 * 
 * @return Entier representant l'option choisie.
 */
int menu_display_main(void);

/**
 * @brief Affiche l'ecran complet des regles du jeu et attend une confirmation.
 * @return void
 */
void menu_display_rules(void);

/**
 * @brief Invite l'utilisateur a saisir un mot de passe et retourne le numero de niveau correspondant.
 * @return Numero du niveau (1 a TOTAL_LEVELS) si valide, 0 sinon.
 */
int menu_ask_password(void);

/**
 * @brief Affiche le tableau des meilleurs scores.
 * @return void
 */
void menu_display_scores(void);

/**
 * @brief Affiche l'ecran de defaite (Game Over).
 * 
 * @param[in] finalScore Score atteint par le joueur avant sa defaite.
 * @return void
 */
void menu_display_game_over(int finalScore);

/**
 * @brief Affiche l'ecran de victoire finale une fois tous les niveaux valides.
 * 
 * @param[in] finalScore Score total cumule par le joueur.
 * @return void
 */
void menu_display_victory(int finalScore);

/**
 * @brief Demande a l'utilisateur le nom du fichier pour sauvegarder sa partie en cours.
 * 
 * @param[out] buffer Chaine de caracteres recevant le nom saisi.
 * @param[in] maxLen Taille maximale du buffer.
 * @return void
 */
void menu_ask_save_name(char *buffer, int maxLen);

/**
 * @brief Demande a l'utilisateur le nom du fichier a charger.
 * 
 * @param[out] buffer Chaine de caracteres recevant le nom saisi.
 * @param[in] maxLen Taille maximale du buffer.
 * @return void
 */
void menu_ask_load_name(char *buffer, int maxLen);

#endif /* MENU_H */
