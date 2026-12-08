/**
 * @file types.h
 * @brief Definitions des structures et types de donnees principaux.
 */

#ifndef TYPES_H
#define TYPES_H

#include "constants.h"

/**
 * @struct Position
 * @brief Coordonnees d'une entite dans la matrice (ligne x, colonne y).
 */
typedef struct {
    int x; /**< Indice de ligne (0 a MAP_ROWS - 1) */
    int y; /**< Indice de colonne (0 a MAP_COLS - 1) */
} Position;

/**
 * @struct Ball
 * @brief Caracteristiques d'une balle rebondissante.
 */
typedef struct {
    Position pos;       /**< Position courante */
    int dx;             /**< Vecteur de deplacement en ligne (+1 ou -1) */
    int dy;             /**< Vecteur de deplacement en colonne (+1 ou -1) */
    int active;         /**< 1 si active, 0 sinon */
} Ball;

/**
 * @struct Snoopy
 * @brief Donnees du joueur Snoopy.
 */
typedef struct {
    Position pos;           /**< Position courante sur le plateau */
    Position lastMove;      /**< Derniere direction empruntee (pour casser/pousser) */
    int lives;              /**< Nombre de vies restantes (initialement 3) */
    int score;              /**< Score total accumule */
    int birdsCollected;     /**< Nombre d'oiseaux recuperes dans le niveau courant (0 a 4) */
} Snoopy;

/**
 * @struct Level
 * @brief Donnees specifiques a un niveau charge.
 */
typedef struct {
    int levelNumber;                        /**< Numero du niveau (1 a TOTAL_LEVELS) */
    char password[MAX_PASSWORD_LEN];        /**< Mot de passe pour acces direct */
    int matrix[MAP_ROWS][MAP_COLS];         /**< Matrice courante du niveau */
    int initialMatrix[MAP_ROWS][MAP_COLS];  /**< Matrice d'origine (en cas de perte de vie) */
    int pushedBlocks[MAP_ROWS][MAP_COLS];   /**< 1 si le bloc a cette case a deja ete pousse */
    Position snoopySpawn;                   /**< Position initiale de Snoopy */
    Position initialBallPositions[MAX_BALLS]; /**< Positions initiales des balles */
    Ball balls[MAX_BALLS];                  /**< Tableau des balles */
    int ballCount;                          /**< Nombre de balles actives */
    int totalBirds;                         /**< Nombre total d'oiseaux a recuperer (4) */
} Level;

/**
 * @struct GameState
 * @brief Etat global de la partie en cours.
 */
typedef struct {
    Level level;            /**< Niveau actuellement joue */
    Snoopy snoopy;          /**< Etat du personnage Snoopy */
    int timeRemaining;      /**< Temps restant en secondes (decompte a partir de 120) */
    int isPaused;           /**< 1 si le jeu est en pause, 0 sinon */
    int isGameOver;         /**< 1 si partie perdue (0 vie), 0 sinon */
    int isVictory;          /**< 1 si le jeu complet est termine avec succes */
    int quitRequested;      /**< 1 si le joueur demande a quitter vers le menu */
    int blinkVisible;       /**< 1 si les blocs clignotants sont visibles */
} GameState;

/**
 * @struct ScoreEntry
 * @brief Entree dans le tableau des meilleurs scores.
 */
typedef struct {
    char name[MAX_NAME_LEN];    /**< Pseudo du joueur */
    int score;                  /**< Score obtenu */
} ScoreEntry;

#endif /* TYPES_H */
