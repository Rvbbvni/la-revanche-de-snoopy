/**
 * @file save.h
 * @brief Sauvegarde et chargement d'une partie et gestion des meilleurs scores.
 */

#ifndef SAVE_H
#define SAVE_H

#include "types.h"

#define MAX_SCORES_RECORDED 5
#define DEFAULT_SCORES_FILE "scores.txt"

/**
 * @brief Sauvegarde l'etat complet de la partie en cours dans un fichier texte.
 *        Enregistre la position de Snoopy, des balles, de tous les blocs,
 *        le temps restant, le score et les vies.
 * 
 * @param[in] filename Nom ou chemin du fichier cible.
 * @param[in] state Pointeur constant vers l'etat de jeu a sauvegarder.
 * @return 1 si la sauvegarde a reussi, 0 en cas d'echec.
 */
int save_game(const char *filename, const GameState *state);

/**
 * @brief Charge une partie precedemment sauvegardee depuis un fichier.
 * 
 * @param[in] filename Nom ou chemin du fichier source.
 * @param[out] state Pointeur vers la structure GameState a restaurer.
 * @return 1 si le chargement a reussi, 0 en cas d'echec.
 */
int load_game(const char *filename, GameState *state);

/**
 * @brief Enregistre un nouveau score dans le fichier des scores.
 * 
 * @param[in] filename Chemin du fichier des scores.
 * @param[in] playerName Nom ou pseudo du joueur.
 * @param[in] score Score obtenu.
 * @return 1 si l'enregistrement a reussi, 0 sinon.
 */
int save_high_score(const char *filename, const char *playerName, int score);

/**
 * @brief Charge la liste des meilleurs scores enregistres.
 * 
 * @param[in] filename Chemin du fichier des scores.
 * @param[out] entries Tableau recevant les scores charges.
 * @param[in] maxEntries Nombre maximal d'entrees a charger.
 * @return Nombre reel d'entrees chargees.
 */
int load_high_scores(const char *filename, ScoreEntry entries[], int maxEntries);

#endif /* SAVE_H */
