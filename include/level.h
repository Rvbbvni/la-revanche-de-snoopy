/**
 * @file level.h
 * @brief Gestion du chargement, de l'affichage et de la resolution des niveaux.
 */

#ifndef LEVEL_H
#define LEVEL_H

#include "types.h"

/**
 * @brief Charge un niveau a partir d'un fichier texte formatte (matrice 10x20).
 * 
 * @param[in] filepath Chemin absolu ou relatif vers le fichier niveau (.txt).
 * @param[in,out] level Pointeur vers la structure Level a initialiser.
 * @param[in,out] snoopy Pointeur vers Snoopy pour extraire sa position de depart.
 * @return 1 si le chargement a reussi, 0 en cas d'erreur de lecture.
 */
int level_load_from_file(const char *filepath, Level *level, Snoopy *snoopy);

/**
 * @brief Affiche la grille du niveau, les elements de jeu, le cadre et le statut.
 * 
 * @param[in] state Pointeur constant vers l'etat de jeu actuel.
 * @return void
 */
void level_display(const GameState *state);

/**
 * @brief Verifie si le niveau courant est gagne (les 4 oiseaux ont ete recoltes).
 * 
 * @param[in] state Pointeur constant vers l'etat de jeu.
 * @return 1 si les 4 oiseaux sont recuperes, 0 sinon.
 */
int level_is_completed(const GameState *state);

/**
 * @brief Reinitialise la matrice et les positions de Snoopy et des balles
 *        apres une perte de vie, sans reinitialiser le score.
 * 
 * @param[in,out] state Pointeur vers l'etat de jeu.
 * @return void
 */
void level_reset_positions(GameState *state);

/**
 * @brief Retourne le mot de passe secret correspondant a un numero de niveau donne.
 * 
 * @param[in] levelNum Numero du niveau (1 a TOTAL_LEVELS).
 * @return Chaine constante contenant le mot de passe.
 */
const char* level_get_password(int levelNum);

/**
 * @brief Verifie si un mot de passe correspond a un niveau valide.
 * 
 * @param[in] password Chaine saisie par l'utilisateur.
 * @return Numero du niveau correspondant (1 a TOTAL_LEVELS), ou 0 si mot de passe invalide.
 */
int level_verify_password(const char *password);

#endif /* LEVEL_H */
