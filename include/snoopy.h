/**
 * @file snoopy.h
 * @brief Gestion des deplacements, collisions et actions de Snoopy (pousser, casser).
 */

#ifndef SNOOPY_H
#define SNOOPY_H

#include "types.h"

/**
 * @brief Initialise les parametres du personnage Snoopy.
 * 
 * @param[out] snoopy Pointeur vers l'instance Snoopy a initialiser.
 * @param[in] startPos Coordonnees initiales de spawn.
 * @param[in] lives Nombre de vies initiales.
 * @param[in] score Score de depart.
 * @return void
 */
void snoopy_init(Snoopy *snoopy, Position startPos, int lives, int score);

/**
 * @brief Tente de deplacer Snoopy d'une case dans une direction (haut, bas, gauche, droite).
 *        Gere les collisions avec les murs, les blocs, les pieges et la collecte des oiseaux.
 * 
 * @param[in,out] state Pointeur vers l'etat global du jeu.
 * @param[in] dirX Deplacement en ligne (-1, 0, 1).
 * @param[in] dirY Deplacement en colonne (-1, 0, 1).
 * @return 1 si le deplacement a ete effectue, 0 s'il a ete bloque par un obstacle.
 */
int snoopy_move(GameState *state, int dirX, int dirY);

/**
 * @brief Action de casser le bloc situe devant Snoopy (selon son dernier deplacement).
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return 1 si un bloc cassable a ete detruit, 0 sinon.
 */
int snoopy_break_block(GameState *state);

/**
 * @brief Tente de pousser un bloc pousse par Snoopy.
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @param[in] blockX Ligne actuelle du bloc.
 * @param[in] blockY Colonne actuelle du bloc.
 * @param[in] dirX Direction de poussee en ligne.
 * @param[in] dirY Direction de poussee en colonne.
 * @param[in] isAuto 1 si le bloc est a deplacement automatique (fleche), 0 si case par case.
 * @return 1 si le bloc a pu etre pousse, 0 sinon.
 */
int snoopy_push_block(GameState *state, int blockX, int blockY, int dirX, int dirY, int isAuto);

/**
 * @brief Gere la mort de Snoopy (perte d'une vie, reinitialisation ou fin de partie).
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void snoopy_lose_life(GameState *state);

#endif /* SNOOPY_H */
