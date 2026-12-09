/**
 * @file menu.c
 * @brief Implementation des ecrans de menus, regles et scores.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/menu.h"
#include "../include/save.h"
#include "../include/level.h"
#include "../include/constants.h"
#include "../include/console_utils.h"

int menu_display_main(void) {
    console_clear();
    console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
    printf("============================================================\n");
    printf("                   LA REVANCHE DE SNOOPY                    \n");
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("  [1] Regles du jeu\n");
    printf("  [2] Lancer un nouveau Jeu (Niveau 1)\n");
    printf("  [3] Charger une partie\n");
    printf("  [4] Lancer directement un niveau via Mot de passe\n");
    printf("  [5] Tableau des Scores\n");
    printf("  [6] Quitter\n\n");

    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("Votre choix (1-6) : ");
    console_reset_color();

    console_flush_input();
    int choice = 0;
    while (1) {
        if (console_key_pressed()) {
            int ch = console_get_key();
            if (ch >= '1' && ch <= '6') {
                choice = ch - '0';
                printf("%d\n", choice);
                console_sleep(200);
                break;
            }
        }
        console_sleep(20);
    }

    return choice;
}

void menu_display_rules(void) {
    console_clear();
    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("============================================================\n");
    printf("                       REGLES DU JEU                        \n");
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" Objectif :\n");
    printf("  Recuperer les 4 oiseaux (B) situes dans les coins en moins de 120s.\n\n");

    printf(" Personnage (Snoopy - S) :\n");
    printf("  - Deplacement : Touches flechees (Haut, Bas, Gauche, Droite).\n");
    printf("  - Casser un bloc : Touche Espace ou 'B'.\n");
    printf("  - Vies : 3 vies au depart. A 0 vie, c'est le Game Over.\n\n");

    printf(" Obstacles et Elements :\n");
    printf("  - # (Bloc cassable) : Peut etre detruit avec Espace.\n");
    printf("  - > (Bloc fleche auto) : Pousse une fois, glisse jusqu'a un mur.\n");
    printf("  - + (Bloc poussable) : Poussable une seule fois case par case.\n");
    printf("  - X (Bloc piege) : Mort instantanee au contact !\n");
    printf("  - = (Bloc invincible) : Ne peut etre ni traverse ni detruit.\n");
    printf("  - ~ (Bloc clignotant) : Apparait et disparait.\n");
    printf("  - O (Balle) : Se deplace en diagonale, rebondit sur les murs et\n");
    printf("                traverse les obstacles. Mortelle pour Snoopy !\n\n");

    printf(" Commandes globales en jeu :\n");
    printf("  - 'P' : Mettre le jeu en Pause / Reprendre.\n");
    printf("  - 'S' (ou 'K') : Sauvegarder la partie en cours.\n");
    printf("  - 'Echap' : Quitter la partie et revenir au menu principal.\n\n");

    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("Appuyez sur une touche pour revenir au menu principal...");
    console_reset_color();
    console_flush_input();
    console_get_key();
}

int menu_ask_password(void) {
    console_clear();
    console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
    printf("============================================================\n");
    printf("                 ACCES PAR MOT DE PASSE                     \n");
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("Entrez le mot de passe du niveau (ex: SN01, SN02, ...) : ");
    char pwd[MAX_PASSWORD_LEN] = {0};
    console_read_line(pwd, sizeof(pwd));

    int levelNum = level_verify_password(pwd);
    if (levelNum > 0) {
        console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
        printf("\nMot de passe valide ! Chargement du niveau %d...\n", levelNum);
        console_sleep(1000);
        return levelNum;
    } else {
        console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
        printf("\nMot de passe incorrect !\n");
        console_sleep(1200);
        return 0;
    }
}

void menu_display_scores(void) {
    console_clear();
    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("============================================================\n");
    printf("                  MEILLEURS SCORES (TOP 5)                  \n");
    printf("============================================================\n\n");

    ScoreEntry entries[MAX_SCORES_RECORDED];
    int count = load_high_scores(DEFAULT_SCORES_FILE, entries, MAX_SCORES_RECORDED);

    if (count == 0) {
        console_set_color(COLOR_DARKGRAY, COLOR_BLACK);
        printf("  Aucun score enregistre pour le moment.\n\n");
    } else {
        console_set_color(COLOR_WHITE, COLOR_BLACK);
        printf("  RANG | JOUEUR               | SCORE      \n");
        printf("  -----+----------------------+------------\n");
        for (int i = 0; i < count; i++) {
            printf("  #%d   | %-20s | %6d pts\n", i + 1, entries[i].name, entries[i].score);
        }
        printf("\n");
    }

    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("Appuyez sur une touche pour revenir au menu principal...");
    console_reset_color();
    console_flush_input();
    console_get_key();
}

void menu_display_game_over(int finalScore) {
    console_clear();
    console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
    printf("\n\n");
    printf("  ######      ###    ##     ## ########     #######  ##     ## ######## ########  \n");
    printf(" ##    ##    ## ##   ###   ### ##          ##     ## ##     ## ##       ##     ## \n");
    printf(" ##         ##   ##  #### #### ##          ##     ## ##     ## ##       ##     ## \n");
    printf(" ##   #### ##     ## ## ### ## ######      ##     ## ##     ## ######   ########  \n");
    printf(" ##    ##  ######### ##     ## ##          ##     ##  ##   ##  ##       ##   ##   \n");
    printf(" ##    ##  ##     ## ##     ## ##          ##     ##   ## ##   ##       ##    ##  \n");
    printf("  ######   ##     ## ##     ## ########     #######     ###    ######## ##     ## \n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("               Vous n'avez plus de vies ! Score final : %d pts\n\n", finalScore);

    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("          Appuyez sur une touche pour revenir au menu principal...");
    console_reset_color();
    console_sleep(500);
    console_flush_input();
    console_get_key();
}

void menu_display_victory(int finalScore) {
    console_clear();
    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("\n\n");
    printf(" ##     ## ####  ######  ########  #######  #### ########  ######## \n");
    printf(" ##     ##  ##  ##    ##    ##    ##     ##  ##  ##     ## ##       \n");
    printf(" ##     ##  ##  ##          ##    ##     ##  ##  ##     ## ##       \n");
    printf(" ##     ##  ##  ##          ##    ##     ##  ##  ########  ######   \n");
    printf("  ##   ##   ##  ##          ##    ##     ##  ##  ##   ##   ##       \n");
    printf("   ## ##    ##  ##    ##    ##    ##     ##  ##  ##    ##  ##       \n");
    printf("    ###    ####  ######     ##     #######  #### ##     ## ######## \n\n");

    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("       FELICITATIONS ! Vous avez sauve tous les oiseaux de tous les niveaux !\n");
    printf("                         Score Total : %d points !\n\n", finalScore);

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" Entrez votre nom pour enregistrer votre score : ");
    char playerName[MAX_NAME_LEN] = {0};
    if (!console_read_line(playerName, sizeof(playerName))) {
        strncpy(playerName, "Joueur", sizeof(playerName) - 1);
        playerName[sizeof(playerName) - 1] = '\0';
    } else {
        /* Remplacer les espaces pour garder un format simple dans scores.txt */
        for (int i = 0; playerName[i] != '\0'; i++) {
            if (playerName[i] == ' ' || playerName[i] == '\t') {
                playerName[i] = '_';
            }
        }
    }

    save_high_score(DEFAULT_SCORES_FILE, playerName, finalScore);

    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("\n Score enregistre avec succes ! Appuyez sur une touche...");
    console_reset_color();
    console_flush_input();
    console_get_key();
}

void menu_ask_save_name(char *buffer, int maxLen) {
    console_clear();
    console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
    printf("============================================================\n");
    printf("                   SAUVEGARDE DE LA PARTIE                  \n");
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("Entrez le nom du fichier de sauvegarde (ex: save1.txt) : ");
    if (!console_read_line(buffer, maxLen) && buffer && maxLen > 0) {
        buffer[0] = '\0';
    }
}

void menu_ask_load_name(char *buffer, int maxLen) {
    console_clear();
    console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
    printf("============================================================\n");
    printf("                   CHARGER UNE PARTIE                       \n");
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("Entrez le nom du fichier a charger (ex: save1.txt) : ");
    if (!console_read_line(buffer, maxLen) && buffer && maxLen > 0) {
        buffer[0] = '\0';
    }
}
