/**
 * @file constants.h
 * @brief Constantes globales du projet "La revanche de Snoopy".
 * 
 * Contient les dimensions de la grille, les identifiants d'éléments de décor,
 * les temps impartis, les codes touches et les couleurs d'affichage.
 */

#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ========================================================================= */
/*                              DIMENSIONS DU JEU                           */
/* ========================================================================= */
#define MAP_ROWS            10      /**< Nombre de lignes de la matrice */
#define MAP_COLS            20      /**< Nombre de colonnes de la matrice */
#define TOTAL_LEVELS        4       /**< Nombre minimum de niveaux (1 par membre d'equipe) */

/* ========================================================================= */
/*                              PARAMETRES DE JEU                            */
/* ========================================================================= */
#define INITIAL_LIVES       3       /**< Nombre de vies initiales */
#define TIME_LIMIT_SECONDS  120     /**< Duree impartie par niveau en secondes (2 minutes) */
#define BLINK_INTERVAL_MS   1000    /**< Frequence de changement des blocs clignotants */
#define SCORE_MULTIPLIER    100     /**< Facteur de calcul du score : Temps restant * 100 */
#define BIRDS_TO_WIN        4       /**< 4 oiseaux aux 4 coins a recuperer pour gagner */
#define MAX_BALLS           2       /**< Maximum 2 balles par niveau */

/* ========================================================================= */
/*                      IDENTIFIANTS DANS LES FICHIERS TEXTE                */
/* ========================================================================= */
#define ID_EMPTY            0       /**< Case vide */
#define ID_BLOCK_BREAKABLE  1       /**< Bloc cassable */
#define ID_BLOCK_AUTO_PUSH  2       /**< Bloc poussable a deplacement auto (fleche) */
#define ID_BLOCK_TRAP       3       /**< Bloc piege (mort instantanee) */
#define ID_BLOCK_INVINCIBLE 4       /**< Bloc invincible / fixe */
#define ID_BLOCK_BLINKING   5       /**< Bloc a disparition / apparition */
#define ID_BLOCK_PUSHABLE   6       /**< Bloc a pousser case par case */
#define ID_SNOOPY           7       /**< Personnage Snoopy */
#define ID_BALL             8       /**< Balle rebondissante */
#define ID_BIRD             9       /**< Oiseau a sauver */

/* ========================================================================= */
/*                      CARACTERES D'AFFICHAGE EN CONSOLE                   */
/* ========================================================================= */
/* Modifiables facilement selon la page de code ou la personnalisation       */
#define CHAR_EMPTY          ' '
#define CHAR_BLOCK_BREAK    '#'     /**< Bloc cassable (ou 0x06 trèfle/pique en CP850) */
#define CHAR_BLOCK_AUTO     '>'     /**< Bloc fleche auto (ou 0x1A en CP850) */
#define CHAR_BLOCK_TRAP     'X'     /**< Bloc piege (ou 0x05 en CP850) */
#define CHAR_BLOCK_INVINC   '='     /**< Bloc invincible (ou 0x0F soleil en CP850) */
#define CHAR_BLOCK_BLINK    '~'     /**< Bloc clignotant */
#define CHAR_BLOCK_PUSH     '+'     /**< Bloc poussable case par case */
#define CHAR_SNOOPY         'S'     /**< Snoopy (ou 0x01 smiley en CP850) */
#define CHAR_BALL           'O'     /**< Balle (ou 0x0B signe masculin en CP850) */
#define CHAR_BIRD           'B'     /**< Oiseau (ou 0x0E note de musique en CP850) */

/* ========================================================================= */
/*                              TOUCHES CLAVIER                             */
/* ========================================================================= */
/* Codes internes distincts des caracteres ASCII (ex. 'P' et 'K'). */
#define KEY_UP_ARROW        256
#define KEY_DOWN_ARROW      257
#define KEY_LEFT_ARROW      258
#define KEY_RIGHT_ARROW     259

#define KEY_UP_Z            'z'
#define KEY_UP_Z_MAJ        'Z'
#define KEY_DOWN_S          's'
#define KEY_DOWN_S_MAJ      'S'
#define KEY_LEFT_Q          'q'
#define KEY_LEFT_Q_MAJ      'Q'
#define KEY_RIGHT_D         'd'
#define KEY_RIGHT_D_MAJ     'D'

#define KEY_BREAK_SPACE     ' '     /**< Touche pour casser un bloc */
#define KEY_BREAK_B         'b'     /**< Alternative pour casser */
#define KEY_PAUSE           'p'     /**< Touche pause */
#define KEY_SAVE            'k'     /**< Touche sauvegarde rapide en jeu */
#define KEY_ESCAPE          27      /**< Touche Echap */

/* ========================================================================= */
/*                          TAILLES CHAINES & CHEMINS                        */
/* ========================================================================= */
#define MAX_PATH_LEN        260
#define MAX_PASSWORD_LEN    16
#define MAX_NAME_LEN        32

#endif /* CONSTANTS_H */
