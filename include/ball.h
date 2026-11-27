/**
 * @file ball.h
 * @brief Gestion de la trajectoire, des rebonds et des collisions de la balle.
 */

#ifndef BALL_H
#define BALL_H

#include "types.h"

/**
 * @brief Initialise une balle avec une position et une direction initiale diagonale.
 * 
 * @param[out] ball Pointeur vers la structure Ball a configurer.
 * @param[in] startPos Position de depart dans la grille.
 * @param[in] dx Direction diagonale en X (+1 ou -1).
 * @param[in] dy Direction diagonale en Y (+1 ou -1).
 * @return void
 */
void ball_init(Ball *ball, Position startPos, int dx, int dy);

/**
 * @brief Met a jour la position de la balle (deplacement diagonal).
 *        Rebondit sur les 4 murs exterieurs et traverse les obstacles du plateau.
 * 
 * @param[in,out] ball Pointeur vers la balle a deplacer.
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void ball_update(Ball *ball, GameState *state);

/**
 * @brief Verifie si la balle est en collision avec Snoopy.
 * 
 * @param[in] ball Pointeur constant vers la balle.
 * @param[in] snoopy Pointeur constant vers Snoopy.
 * @return 1 si collision detectee (mort), 0 sinon.
 */
int ball_check_collision_snoopy(const Ball *ball, const Snoopy *snoopy);

#endif /* BALL_H */
