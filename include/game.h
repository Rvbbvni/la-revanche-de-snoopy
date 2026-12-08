/**
 * @file game.h
 * @brief Boucle de jeu principale, orchestration des niveaux, timers et entrees joueur.
 */

#ifndef GAME_H
#define GAME_H

#include "types.h"

/**
 * @brief Initialise une nouvelle session de jeu a partir d'un niveau donne.
 * 
 * @param[out] state Pointeur vers l'etat de jeu a initialiser.
 * @param[in] startingLevel Numero du niveau de depart (1 a TOTAL_LEVELS).
 * @return 1 si l'initialisation a reussi, 0 en cas d'erreur de chargement de niveau.
 */
int game_init(GameState *state, int startingLevel);

/**
 * @brief Lance une partie complete a partir d'un niveau specifie.
 * 
 * @param[in] startingLevel Niveau auquel commencer la partie (1 a TOTAL_LEVELS).
 * @return void
 */
void game_start_new(int startingLevel);

/**
 * @brief Execute la boucle principale de jeu (affichage, gestion du temps, entrees, physique).
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu en cours d'execution.
 * @return void
 */
void game_run_loop(GameState *state);

/**
 * @brief Traite une entree clavier issue du joueur (deplacement, action, pause, sauvegarde).
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @param[in] key Code de la touche enfoncee.
 * @return void
 */
void game_handle_input(GameState *state, int key);

/**
 * @brief Met a jour les entites autonomes du monde (balles, timer, verifications de statut).
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void game_update(GameState *state);

/**
 * @brief Alterne l'etat des blocs clignotants et applique la perte de vie si un bloc
 *        reapparait sur la position de Snoopy.
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void game_toggle_blink(GameState *state);

/**
 * @brief Passe au niveau suivant apres victoire ou declenche la victoire finale.
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void game_next_level(GameState *state);

#endif /* GAME_H */
