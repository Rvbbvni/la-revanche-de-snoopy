/**
 * @file console_utils.h
 * @brief Fonctions utilitaires d'affichage et de gestion de la console Windows.
 */

#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

#define COLOR_BLACK         0
#define COLOR_BLUE          1
#define COLOR_GREEN         2
#define COLOR_CYAN          3
#define COLOR_RED           4
#define COLOR_MAGENTA       5
#define COLOR_BROWN         6
#define COLOR_LIGHTGRAY     7
#define COLOR_DARKGRAY      8
#define COLOR_LIGHTBLUE     9
#define COLOR_LIGHTGREEN    10
#define COLOR_LIGHTCYAN     11
#define COLOR_LIGHTRED      12
#define COLOR_LIGHTMAGENTA  13
#define COLOR_YELLOW        14
#define COLOR_WHITE         15

/**
 * @brief Initialise la console (titre, encodage et masquage du curseur).
 * @return void
 */
void console_init(void);

/**
 * @brief Efface l'ecran de la console.
 * @return void
 */
void console_clear(void);

/**
 * @brief Positionne le curseur a une coordonnee specifique (x, y).
 * @param[in] x Colonne (axe horizontal).
 * @param[in] y Ligne (axe vertical).
 * @return void
 */
void console_set_cursor(int x, int y);

/**
 * @brief Masque le curseur clignotant de la console.
 * @return void
 */
void console_hide_cursor(void);

/**
 * @brief Modifie la couleur du texte et du fond dans la console.
 * @param[in] textColor Code couleur du texte (0-15).
 * @param[in] bgColor Code couleur du fond (0-15).
 * @return void
 */
void console_set_color(int textColor, int bgColor);

/**
 * @brief Reinitialise les couleurs de la console aux valeurs par defaut.
 * @return void
 */
void console_reset_color(void);

/**
 * @brief Verifie si une touche a ete pressee sans bloquer l'execution.
 * @return 1 si une touche est en attente, 0 sinon.
 */
int console_key_pressed(void);

/**
 * @brief Recupere le code de la touche pressee (gere les touches etendues comme les fleches).
 * @return Entier representant le code touche.
 */
int console_get_key(void);

/**
 * @brief Vide le tampon d'entree clavier pour eviter les touches residuelles.
 * @return void
 */
void console_flush_input(void);

/**
 * @brief Lit une ligne de texte en mode canonique avec echo (multiplateforme).
 * @param[out] buffer Buffer recevant la chaine saisie (sans retour a la ligne).
 * @param[in] maxLen Taille maximale du buffer en octets.
 * @return 1 si une saisie non vide a ete lue, 0 sinon.
 */
int console_read_line(char *buffer, int maxLen);

/**
 * @brief Suspend l'execution pendant un nombre specifie de millisecondes.
 * @param[in] ms Duree en millisecondes.
 * @return void
 */
void console_sleep(int ms);

/**
 * @brief Retourne une horloge monotone en millisecondes.
 * @return Temps monotone ecoule en millisecondes.
 */
long long console_get_time_ms(void);

#endif /* CONSOLE_UTILS_H */
