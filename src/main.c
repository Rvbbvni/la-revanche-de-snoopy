/**
 * @file main.c
 * @brief Point d'entree du projet "La revanche de Snoopy".
 * 
 * Initialise l'environnement console et orchestre le menu principal.
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/constants.h"
#include "../include/types.h"
#include "../include/console_utils.h"
#include "../include/menu.h"
#include "../include/game.h"
#include "../include/save.h"

int main(void) {
    /* Initialisation de la console Windows (titre, encodage CP850, masquage curseur) */
    console_init();

    int running = 1;
    while (running) {
        int choice = menu_display_main();

        switch (choice) {
            case 1:
                /* 1. Affichage des regles */
                menu_display_rules();
                break;

            case 2:
                /* 2. Nouveau jeu a partir du niveau 1 */
                game_start_new(1);
                break;

            case 3: {
                /* 3. Charger une partie sauvegardee */
                char loadName[MAX_PATH_LEN] = {0};
                menu_ask_load_name(loadName, sizeof(loadName));

                GameState loadedState;
                if (load_game(loadName, &loadedState)) {
                    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
                    printf("\nPartie chargee avec succes ! Lancement...\n");
                    console_sleep(1000);
                    game_run_loop(&loadedState);
                } else {
                    console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
                    printf("\nErreur : Impossible d'ouvrir ou lire le fichier '%s' !\n", loadName);
                    console_reset_color();
                    console_sleep(1500);
                }
                break;
            }

            case 4: {
                /* 4. Lancer directement un niveau via Mot de passe */
                int targetLevel = menu_ask_password();
                if (targetLevel > 0) {
                    game_start_new(targetLevel);
                }
                break;
            }

            case 5:
                /* 5. Tableau des scores */
                menu_display_scores();
                break;

            case 6:
                /* 6. Quitter */
                running = 0;
                break;

            default:
                break;
        }
    }

    /* Restauration de la console avant de quitter */
    console_clear();
    console_reset_color();
    printf("Merci d'avoir joue a La revanche de Snoopy ! A bientot.\n");

    return 0;
}
